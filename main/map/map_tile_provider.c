#include "map_tile_provider.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "esp_rom_crc.h"
#include "freertos/FreeRTOS.h"
#include "hal/rp2040_bridge.h"
#include "storage/map_tile_store.h"

#define D1L_MAP_PROVIDER_FILE_TIMEOUT_MS 10000U
#define D1L_MAP_PROVIDER_CONFIG_TMP_PATH "map/offline-provider.tmp"
#define D1L_MAP_PROVIDER_BACKUP_PATH "map/offline-provider.bad"
#define D1L_MAP_PROVIDER_DEFAULT_AVERAGE_TILE_BYTES (64U * 1024U)

static const char s_default_provider_manifest[] =
    "{\"schema\":1,"
    "\"source_id\":\"nrcan-cbmt\","
    "\"attribution\":\"Natural Resources Canada; Open Government Licence - Canada\","
    "\"license_url\":\"https://open.canada.ca/en/open-government-licence-canada\","
    "\"offline_storage_permitted\":true,"
    "\"background_prefetch_permitted\":true,"
    "\"network_url_template\":\"https://maps.geogratis.gc.ca/wms/CBMT?"
    "mode=tile&tilemode=gmap&layers=National%20Sub_national%20Regional%20Sub_regional"
    "&tile={x}+{y}+{z}\","
    "\"tile_template\":\"z{z}/x{x}/y{y}.png\","
    "\"max_zoom\":15,"
    "\"average_tile_bytes\":65536,"
    "\"cache_budget_mb\":18432,"
    "\"minimum_request_interval_ms\":1000}\n";

_Static_assert(sizeof(s_default_provider_manifest) - 1U <=
                   D1L_MAP_PROVIDER_CONFIG_MAX_BYTES,
               "default map provider manifest exceeds configured maximum");

static portMUX_TYPE s_provider_lock = portMUX_INITIALIZER_UNLOCKED;
static d1l_map_tile_provider_t s_provider;
static bool s_provider_initialized;
static esp_err_t s_provider_last_refresh_result = ESP_ERR_INVALID_STATE;
static uint32_t s_provider_refresh_generation;
static const char *s_provider_error_field;
static uint32_t s_provider_config_bytes;
static uint32_t s_invalid_crc;
static uint32_t s_repair_crc;
static uint32_t s_repair_generation;
static bool s_repair_requested;
static esp_err_t s_repair_result = ESP_ERR_INVALID_STATE;
static const char *s_repair_stage = "idle";
static bool s_repeated_invalid_read;
static uint32_t s_default_bytes_matching;

static bool source_id_valid(const char *value)
{
    if (!value || value[0] == '\0') {
        return false;
    }
    size_t length = 0U;
    while (value[length] != '\0') {
        const unsigned char ch = (unsigned char)value[length];
        if (!((ch >= 'A' && ch <= 'Z') ||
              (ch >= 'a' && ch <= 'z') ||
              (ch >= '0' && ch <= '9') ||
              ch == '-' || ch == '_')) {
            return false;
        }
        if (++length > D1L_MAP_PROVIDER_SOURCE_ID_MAX) {
            return false;
        }
    }
    return strcmp(value, D1L_MAP_TILE_SOURCE_ID) != 0;
}

static bool safe_text(const char *value, size_t capacity)
{
    if (!value || value[0] == '\0') {
        return false;
    }
    for (size_t i = 0U; i < capacity; ++i) {
        const unsigned char ch = (unsigned char)value[i];
        if (ch == '\0') {
            return true;
        }
        if (ch < 32U || ch > 126U || ch == '"' || ch == '\\') {
            return false;
        }
    }
    return false;
}

static size_t token_count(const char *text, const char *token)
{
    size_t count = 0U;
    if (!text || !token || token[0] == '\0') {
        return 0U;
    }
    const size_t token_length = strlen(token);
    const char *cursor = text;
    while ((cursor = strstr(cursor, token)) != NULL) {
        ++count;
        cursor += token_length;
    }
    return count;
}

static bool url_template_valid(const char *value)
{
    return safe_text(value, D1L_MAP_PROVIDER_URL_MAX + 1U) &&
           strncmp(value, "https://", 8U) == 0 &&
           token_count(value, "{z}") == 1U &&
           token_count(value, "{x}") == 1U &&
           token_count(value, "{y}") == 1U &&
           strchr(value, '#') == NULL;
}

static bool ascii_equal_case_insensitive(const char *left,
                                         size_t left_length,
                                         const char *right)
{
    if (!left || !right || strlen(right) != left_length) {
        return false;
    }
    for (size_t i = 0U; i < left_length; ++i) {
        if (tolower((unsigned char)left[i]) !=
            tolower((unsigned char)right[i])) {
            return false;
        }
    }
    return true;
}

static bool osm_standard_url(const char *value)
{
    static const char host[] = "tile.openstreetmap.org";
    if (!value || strncmp(value, "https://", 8U) != 0) {
        return false;
    }
    const size_t host_length = sizeof(host) - 1U;
    const size_t value_length = strlen(value);
    for (size_t i = 8U; i + host_length <= value_length; ++i) {
        if (ascii_equal_case_insensitive(
                &value[i], host_length, host)) {
            return true;
        }
    }
    return false;
}

bool d1l_map_tile_provider_uses_osm_standard(
    const d1l_map_tile_provider_t *provider)
{
    return provider &&
           (strcmp(provider->source_id, D1L_MAP_TILE_SOURCE_ID) == 0 ||
            osm_standard_url(provider->url_template));
}

static const char *skip_space(const char *cursor)
{
    while (*cursor == ' ' || *cursor == '\n' || *cursor == '\r' || *cursor == '\t') {
        ++cursor;
    }
    return cursor;
}

static const char *json_value(const char *json, const char *key)
{
    const size_t length = strlen(key);
    const char *cursor = json;
    while ((cursor = strchr(cursor, '"')) != NULL) {
        ++cursor;
        const char *end = strchr(cursor, '"');
        if (!end) {
            return NULL;
        }
        if ((size_t)(end - cursor) == length && memcmp(cursor, key, length) == 0) {
            const char *colon = skip_space(end + 1U);
            if (*colon == ':') {
                return skip_space(colon + 1U);
            }
        }
        cursor = end + 1U;
    }
    return NULL;
}

static bool json_string(const char *json,
                        const char *key,
                        char *dest,
                        size_t dest_size)
{
    if (!dest || dest_size == 0U) {
        return false;
    }
    dest[0] = '\0';
    const char *cursor = json_value(json, key);
    if (!cursor || *cursor++ != '"') {
        return false;
    }
    size_t length = 0U;
    while (*cursor && *cursor != '"') {
        const unsigned char ch = (unsigned char)*cursor++;
        if (ch < 32U || ch > 126U || ch == '\\' ||
            length + 1U >= dest_size) {
            dest[0] = '\0';
            return false;
        }
        dest[length++] = (char)ch;
    }
    if (*cursor != '"' || length == 0U) {
        dest[0] = '\0';
        return false;
    }
    dest[length] = '\0';
    return true;
}

static bool json_bool(const char *json, const char *key, bool *out_value)
{
    if (!out_value) {
        return false;
    }
    const char *cursor = json_value(json, key);
    if (!cursor) {
        return false;
    }
    if (strncmp(cursor, "true", 4U) == 0 &&
        (cursor[4] == ',' || cursor[4] == '}' ||
         isspace((unsigned char)cursor[4]))) {
        *out_value = true;
        return true;
    }
    if (strncmp(cursor, "false", 5U) == 0 &&
        (cursor[5] == ',' || cursor[5] == '}' ||
         isspace((unsigned char)cursor[5]))) {
        *out_value = false;
        return true;
    }
    return false;
}

static bool json_u32(const char *json, const char *key, uint32_t *out_value)
{
    if (!out_value) {
        return false;
    }
    const char *cursor = json_value(json, key);
    if (!cursor || *cursor < '0' || *cursor > '9') {
        return false;
    }
    uint32_t value = 0U;
    do {
        const uint32_t digit = (uint32_t)(*cursor++ - '0');
        if (value > (UINT32_MAX - digit) / 10U) {
            return false;
        }
        value = value * 10U + digit;
    } while (*cursor >= '0' && *cursor <= '9');
    cursor = skip_space(cursor);
    if (*cursor != ',' && *cursor != '}') {
        return false;
    }
    *out_value = value;
    return true;
}

void d1l_map_tile_provider_builtin(d1l_map_tile_provider_t *out_provider)
{
    if (!out_provider) {
        return;
    }
    memset(out_provider, 0, sizeof(*out_provider));
    snprintf(out_provider->source_id, sizeof(out_provider->source_id), "%s",
             D1L_MAP_TILE_SOURCE_ID);
    snprintf(out_provider->url_template, sizeof(out_provider->url_template), "%s",
             D1L_MAP_TILE_SOURCE_URL_TEMPLATE);
    snprintf(out_provider->attribution, sizeof(out_provider->attribution), "%s",
             D1L_MAP_TILE_ATTRIBUTION);
    snprintf(out_provider->license_url, sizeof(out_provider->license_url), "%s",
             D1L_MAP_TILE_LICENSE_URL);
    out_provider->network_fetch_allowed = true;
    out_provider->offline_storage_permitted = false;
    out_provider->background_prefetch_permitted = false;
    out_provider->max_zoom = D1L_MAP_TILE_ZOOM_MAX;
    out_provider->average_tile_bytes =
        D1L_MAP_PROVIDER_DEFAULT_AVERAGE_TILE_BYTES;
    out_provider->minimum_request_interval_ms =
        D1L_MAP_PROVIDER_REQUEST_INTERVAL_DEFAULT_MS;
    out_provider->cache_budget_mb =
        D1L_MAP_PROVIDER_CACHE_BUDGET_DEFAULT_MB;
}

static void ensure_initialized(void)
{
    portENTER_CRITICAL(&s_provider_lock);
    if (!s_provider_initialized) {
        d1l_map_tile_provider_builtin(&s_provider);
        s_provider_initialized = true;
    }
    portEXIT_CRITICAL(&s_provider_lock);
}

void d1l_map_tile_provider_snapshot(d1l_map_tile_provider_t *out_provider)
{
    if (!out_provider) {
        return;
    }
    ensure_initialized();
    portENTER_CRITICAL(&s_provider_lock);
    *out_provider = s_provider;
    portEXIT_CRITICAL(&s_provider_lock);
}

void d1l_map_tile_provider_status_snapshot(
    d1l_map_tile_provider_status_t *out_status)
{
    if (!out_status) {
        return;
    }
    ensure_initialized();
    portENTER_CRITICAL(&s_provider_lock);
    out_status->provider = s_provider;
    out_status->last_refresh_result =
        s_provider_last_refresh_result;
    out_status->refresh_generation =
        s_provider_refresh_generation;
    out_status->error_field = s_provider_error_field;
    out_status->config_bytes = s_provider_config_bytes;
    out_status->repair_requested = s_repair_requested;
    out_status->repair_result = s_repair_result;
    out_status->repair_stage = s_repair_stage;
    out_status->repeated_invalid_read = s_repeated_invalid_read;
    out_status->default_bytes_matching = s_default_bytes_matching;
    portEXIT_CRITICAL(&s_provider_lock);
}

static void publish_refresh_result(
    esp_err_t result,
    const d1l_map_tile_provider_t *provider,
    const char *error_field, uint32_t config_bytes, uint32_t invalid_crc,
    uint32_t default_bytes_matching)
{
    portENTER_CRITICAL(&s_provider_lock);
    if (result == ESP_OK && provider) {
        s_provider = *provider;
        s_provider_initialized = true;
    }
    s_provider_error_field = result == ESP_OK ? NULL : error_field;
    s_repeated_invalid_read = result == ESP_ERR_INVALID_RESPONSE &&
        s_provider_last_refresh_result == ESP_ERR_INVALID_RESPONSE &&
        s_provider_config_bytes == config_bytes && s_invalid_crc == invalid_crc;
    s_default_bytes_matching = default_bytes_matching;
    s_provider_config_bytes = config_bytes;
    s_invalid_crc = invalid_crc;
    s_provider_last_refresh_result = result;
    if (s_provider_refresh_generation < UINT32_MAX) {
        ++s_provider_refresh_generation;
    }
    portEXIT_CRITICAL(&s_provider_lock);
}

esp_err_t d1l_map_tile_provider_request_repair(void)
{
    d1l_retained_blob_store_backend_state_t backend = {0};
    if (!d1l_retained_blob_store_backend_state(D1L_RETAINED_BLOB_STORE_ROUTES,
                                                &backend) || !backend.enabled) {
        return ESP_ERR_INVALID_STATE;
    }
    esp_err_t result = ESP_ERR_INVALID_STATE;
    portENTER_CRITICAL(&s_provider_lock);
    if (!s_repair_requested && s_repair_result != ESP_ERR_NOT_FINISHED &&
        s_provider_last_refresh_result == ESP_ERR_INVALID_RESPONSE &&
        s_provider_config_bytes > 0U) {
        s_repair_crc = s_invalid_crc;
        s_repair_generation = backend.generation;
        s_repair_requested = true;
        s_repair_stage = "queued";
        s_repair_result = ESP_ERR_NOT_FINISHED;
        result = ESP_OK;
    }
    portEXIT_CRITICAL(&s_provider_lock);
    return result;
}

static esp_err_t preserve_invalid_config(uint32_t expected_generation, const char **stage)
{
    *stage = "backup_check";
    d1l_rp2040_file_result_t file = {0};
    esp_err_t ret = d1l_rp2040_bridge_file_stat(
        D1L_MAP_PROVIDER_BACKUP_PATH, &file, D1L_MAP_PROVIDER_FILE_TIMEOUT_MS);
    if (ret != ESP_OK || !file.ok || file.exists) {
        return ret == ESP_OK ? ESP_ERR_INVALID_STATE : ret;
    }
    *stage = "card_changed";
    d1l_retained_blob_store_backend_state_t backend = {0};
    if (!d1l_retained_blob_store_backend_state(D1L_RETAINED_BLOB_STORE_ROUTES,
                                                &backend) || !backend.enabled ||
        backend.generation != expected_generation) {
        return ESP_ERR_INVALID_STATE;
    }
    *stage = "backup";
    return d1l_rp2040_bridge_file_rename(
        D1L_MAP_PROVIDER_CONFIG_PATH, D1L_MAP_PROVIDER_BACKUP_PATH, false,
        &file, D1L_MAP_PROVIDER_FILE_TIMEOUT_MS);
}

static esp_err_t seed_default_provider_config(void)
{
    const size_t payload_size = sizeof(s_default_provider_manifest) - 1U;
    d1l_rp2040_file_result_t file = {0};
    const uint8_t *payload = (const uint8_t *)s_default_provider_manifest;
    const esp_err_t written = d1l_rp2040_bridge_file_write_verified(
        D1L_MAP_PROVIDER_CONFIG_TMP_PATH, payload, payload_size,
        esp_rom_crc32_le(0U, payload, (uint32_t)payload_size),
        NULL, NULL, &file, D1L_MAP_PROVIDER_FILE_TIMEOUT_MS);
    if (written != ESP_OK) {
        return written;
    }

    /*
     * Never replace an operator-supplied provider. If one appears between the
     * initial stat and this commit, the non-replacing rename fails closed and
     * refresh reads that file instead.
     */
    const esp_err_t ret = d1l_rp2040_bridge_file_rename(
        D1L_MAP_PROVIDER_CONFIG_TMP_PATH, D1L_MAP_PROVIDER_CONFIG_PATH, false,
        &file, D1L_MAP_PROVIDER_FILE_TIMEOUT_MS);
    if (ret != ESP_OK) {
        (void)d1l_rp2040_bridge_file_delete(
            D1L_MAP_PROVIDER_CONFIG_TMP_PATH, &file,
            D1L_MAP_PROVIDER_FILE_TIMEOUT_MS);
    }
    return ret;
}

static esp_err_t read_provider_config(char *buffer, size_t buffer_size,
                                      uint32_t *config_bytes)
{
    if (!buffer || buffer_size < 2U) {
        return ESP_ERR_INVALID_ARG;
    }
    d1l_rp2040_file_result_t stat = {0};
    esp_err_t ret = d1l_rp2040_bridge_file_stat(
        D1L_MAP_PROVIDER_CONFIG_PATH, &stat,
        D1L_MAP_PROVIDER_FILE_TIMEOUT_MS);
    if (ret != ESP_OK || !stat.ok || stat.is_directory) {
        return ret == ESP_OK ? ESP_ERR_INVALID_STATE : ret;
    }
    if (!stat.exists) {
        return ESP_ERR_NOT_FOUND;
    }
    *config_bytes = stat.size;
    if (stat.size == 0U || stat.size >= buffer_size ||
        stat.size > D1L_MAP_PROVIDER_CONFIG_MAX_BYTES) {
        return ESP_ERR_INVALID_SIZE;
    }
    size_t offset = 0U;
    while (offset < stat.size) {
        const size_t remaining = (size_t)stat.size - offset;
        const size_t requested = remaining < 64U ? remaining : 64U;
        d1l_rp2040_file_result_t read = {0};
        ret = d1l_rp2040_bridge_file_read(
            D1L_MAP_PROVIDER_CONFIG_PATH, (uint32_t)offset,
            (uint8_t *)&buffer[offset], requested, &read,
            D1L_MAP_PROVIDER_FILE_TIMEOUT_MS);
        if (ret != ESP_OK || !read.ok || read.offset != offset ||
            read.length == 0U || read.length > requested) {
            return ret == ESP_OK ? ESP_FAIL : ret;
        }
        offset += read.length;
    }
    buffer[offset] = '\0';
    return ESP_OK;
}

static esp_err_t parse_provider_config(
    const char *json,
    d1l_map_tile_provider_t *out_provider,
    const char **error_field)
{
    if (!json || !out_provider || !error_field) {
        return ESP_ERR_INVALID_ARG;
    }
    d1l_map_tile_provider_t provider = {0};
    uint32_t schema = 0U;
    uint32_t max_zoom = 0U;
    uint32_t average_tile_bytes = 0U;
    uint32_t minimum_request_interval_ms =
        D1L_MAP_PROVIDER_REQUEST_INTERVAL_DEFAULT_MS;
    uint32_t cache_budget_mb =
        D1L_MAP_PROVIDER_CACHE_BUDGET_DEFAULT_MB;
    bool offline_allowed = false;
    bool background_allowed = false;
    *error_field = "schema";
    if (!json_u32(json, "schema", &schema) || schema != 1U) {
        return ESP_ERR_INVALID_RESPONSE;
    }
    *error_field = "source_id";
    if (!json_string(json, "source_id", provider.source_id,
                     sizeof(provider.source_id)) ||
        !source_id_valid(provider.source_id)) {
        return ESP_ERR_INVALID_RESPONSE;
    }
    *error_field = "attribution";
    if (!json_string(json, "attribution", provider.attribution,
                     sizeof(provider.attribution)) ||
        !safe_text(provider.attribution, sizeof(provider.attribution))) {
        return ESP_ERR_INVALID_RESPONSE;
    }
    *error_field = "license_url";
    if (!json_string(json, "license_url", provider.license_url,
                     sizeof(provider.license_url)) ||
        !safe_text(provider.license_url, sizeof(provider.license_url)) ||
        strncmp(provider.license_url, "https://", 8U) != 0) {
        return ESP_ERR_INVALID_RESPONSE;
    }
    *error_field = "offline_storage_permitted";
    if (!json_bool(json, "offline_storage_permitted", &offline_allowed) ||
        !offline_allowed) {
        return ESP_ERR_INVALID_RESPONSE;
    }
    *error_field = "background_prefetch_permitted";
    if (!json_bool(json, "background_prefetch_permitted", &background_allowed)) {
        return ESP_ERR_INVALID_RESPONSE;
    }
    *error_field = "max_zoom";
    if (!json_u32(json, "max_zoom", &max_zoom) ||
        max_zoom < 14U || max_zoom > D1L_MAP_TILE_ZOOM_MAX) {
        return ESP_ERR_INVALID_RESPONSE;
    }
    *error_field = "average_tile_bytes";
    if (!json_u32(json, "average_tile_bytes", &average_tile_bytes) ||
        average_tile_bytes < 4096U ||
        average_tile_bytes > D1L_MAP_TILE_DOWNLOAD_MAX_BYTES) {
        return ESP_ERR_INVALID_RESPONSE;
    }
    *error_field = "minimum_request_interval_ms";
    const char *request_interval =
        json_value(json, "minimum_request_interval_ms");
    if (request_interval && strncmp(request_interval, "null", 4U) != 0 &&
        (!json_u32(json, "minimum_request_interval_ms",
                   &minimum_request_interval_ms) ||
         minimum_request_interval_ms <
             D1L_MAP_PROVIDER_REQUEST_INTERVAL_MIN_MS ||
         minimum_request_interval_ms >
             D1L_MAP_PROVIDER_REQUEST_INTERVAL_MAX_MS)) {
        return ESP_ERR_INVALID_RESPONSE;
    }
    *error_field = "cache_budget_mb";
    const char *cache_budget = json_value(json, "cache_budget_mb");
    if (cache_budget && strncmp(cache_budget, "null", 4U) != 0 &&
        (!json_u32(json, "cache_budget_mb", &cache_budget_mb) ||
         cache_budget_mb < D1L_MAP_PROVIDER_CACHE_BUDGET_MIN_MB ||
         cache_budget_mb > D1L_MAP_PROVIDER_CACHE_BUDGET_MAX_MB)) {
        return ESP_ERR_INVALID_RESPONSE;
    }

    *error_field = "network_url_template";
    const char *url = json_value(json, "network_url_template");
    if (url && strncmp(url, "null", 4U) != 0) {
        if (!json_string(json, "network_url_template",
                         provider.url_template,
                         sizeof(provider.url_template)) ||
            !url_template_valid(provider.url_template)) {
            return ESP_ERR_INVALID_RESPONSE;
        }
        provider.network_fetch_allowed = true;
    }
    if (background_allowed && !provider.network_fetch_allowed) {
        return ESP_ERR_INVALID_RESPONSE;
    }
    /*
     * The built-in OSM Standard endpoint is current-view-only. Never accept a
     * removable-media manifest that attempts to grant offline or bulk rights
     * for that endpoint.
     */
    *error_field = "offline_policy";
    if (d1l_map_tile_provider_uses_osm_standard(&provider)) {
        return ESP_ERR_INVALID_RESPONSE;
    }
    *error_field = NULL;
    provider.configured = true;
    provider.offline_storage_permitted = true;
    provider.background_prefetch_permitted = background_allowed;
    provider.max_zoom = (uint8_t)max_zoom;
    provider.average_tile_bytes = average_tile_bytes;
    provider.minimum_request_interval_ms = minimum_request_interval_ms;
    provider.cache_budget_mb = cache_budget_mb;
    *out_provider = provider;
    return ESP_OK;
}

esp_err_t d1l_map_tile_provider_refresh(
    const d1l_storage_status_t *storage)
{
    ensure_initialized();
    portENTER_CRITICAL(&s_provider_lock);
    const bool repair = s_repair_requested;
    const uint32_t expected_crc = s_repair_crc;
    const uint32_t expected_generation = s_repair_generation;
    s_repair_requested = false;
    portEXIT_CRITICAL(&s_provider_lock);
    if (!storage || !d1l_map_tile_store_sd_ready(storage)) {
        if (repair) {
            portENTER_CRITICAL(&s_provider_lock);
            s_repair_result = ESP_ERR_INVALID_STATE;
            s_repair_stage = "storage_unavailable";
            portEXIT_CRITICAL(&s_provider_lock);
        }
        publish_refresh_result(ESP_ERR_NOT_SUPPORTED, NULL, "storage", 0U, 0U, 0U);
        return ESP_ERR_NOT_SUPPORTED;
    }
    char json[D1L_MAP_PROVIDER_CONFIG_MAX_BYTES + 1U];
    uint32_t config_bytes = 0U;
    const char *error_field = "read";
    esp_err_t read_ret = read_provider_config(json, sizeof(json), &config_bytes);
    if (read_ret == ESP_ERR_NOT_FOUND) {
        const esp_err_t seed_ret = seed_default_provider_config();
        /* Re-read even after a non-replacing rename lost a race to a valid
         * provider. Report a failed seed only if the file is still absent. */
        read_ret = read_provider_config(json, sizeof(json), &config_bytes);
        if (read_ret == ESP_ERR_NOT_FOUND && seed_ret != ESP_OK) {
            error_field = "seed";
            read_ret = seed_ret;
        }
    }
    d1l_map_tile_provider_t provider = {0};
    esp_err_t ret = read_ret;
    if (ret == ESP_OK && memchr(json, '\0', config_bytes)) {
        error_field = "embedded_nul";
        ret = ESP_ERR_INVALID_RESPONSE;
    } else if (ret == ESP_OK && *skip_space(json) != '{') {
        error_field = "document";
        ret = ESP_ERR_INVALID_RESPONSE;
    } else if (ret == ESP_OK) {
        ret = parse_provider_config(json, &provider, &error_field);
    }
    if (ret == ESP_ERR_NOT_FOUND) {
        d1l_map_tile_provider_builtin(&provider);
        ret = ESP_OK;
    }
    const uint32_t invalid_crc = read_ret == ESP_OK && ret == ESP_ERR_INVALID_RESPONSE ?
        esp_rom_crc32_le(0U, (const uint8_t *)json, config_bytes) : 0U;
    if (repair) {
        /* Only the map worker owns the files. Never move a working provider,
         * a changed file, or an existing backup. An interrupted repair leaves
         * the original in .bad and the normal missing-file path can resume. */
        esp_err_t result = ESP_ERR_INVALID_STATE;
        const char *stage = "file_changed";
        if (read_ret == ESP_OK && ret == ESP_ERR_INVALID_RESPONSE &&
            invalid_crc == expected_crc) {
            result = preserve_invalid_config(expected_generation, &stage);
            if (result == ESP_OK) {
                stage = "install_default";
                result = seed_default_provider_config();
                if (result == ESP_OK) {
                    stage = "readback";
                    ret = read_provider_config(json, sizeof(json), &config_bytes);
                    if (ret == ESP_OK) {
                        ret = config_bytes == sizeof(s_default_provider_manifest) - 1U &&
                              memcmp(json, s_default_provider_manifest, config_bytes) == 0 ?
                            parse_provider_config(json, &provider, &error_field) :
                            ESP_ERR_INVALID_RESPONSE;
                    }
                    result = ret;
                }
            }
        }
        portENTER_CRITICAL(&s_provider_lock);
        s_repair_stage = result == ESP_OK ? "restored" : stage;
        s_repair_result = result == ESP_ERR_NOT_FINISHED ? ESP_FAIL : result;
        portEXIT_CRITICAL(&s_provider_lock);
    }
    uint32_t matching = 0U;
    if (read_ret == ESP_OK && config_bytes == sizeof(s_default_provider_manifest) - 1U) {
        for (size_t i = 0U; i < config_bytes; ++i) {
            matching += json[i] == s_default_provider_manifest[i];
        }
    }
    publish_refresh_result(
        ret, ret == ESP_OK ? &provider : NULL, error_field, config_bytes, invalid_crc, matching);
    memset(json, 0, sizeof(json));
    return ret;
}

bool d1l_map_tile_provider_path(
    const d1l_map_tile_provider_t *provider,
    uint8_t z,
    uint32_t x,
    uint32_t y,
    char *dest,
    size_t dest_size)
{
    if (!provider || !dest || dest_size == 0U ||
        z > provider->max_zoom ||
        !d1l_map_tile_store_coord_valid(z, x, y)) {
        return false;
    }
    const char *directory = provider->configured ?
        provider->source_id : "openstreetmap";
    const int written = snprintf(
        dest, dest_size, "map/tiles/%s/z%u/x%lu/y%lu.png",
        directory, (unsigned)z, (unsigned long)x, (unsigned long)y);
    return written > 0 && (size_t)written < dest_size;
}

bool d1l_map_tile_provider_attribution_path(
    const d1l_map_tile_provider_t *provider,
    bool temporary,
    char *dest,
    size_t dest_size)
{
    if (!provider || !dest || dest_size == 0U) {
        return false;
    }
    const char *directory = provider->configured ?
        provider->source_id : "openstreetmap";
    const int written = snprintf(
        dest, dest_size, "map/tiles/%s/attribution.%s",
        directory, temporary ? "tmp" : "json");
    return written > 0 && (size_t)written < dest_size;
}
