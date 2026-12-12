#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "map/map_prefetch_service.h"
#include "storage/map_tile_store.h"
#include "esp_rom_crc.h"

static unsigned char bytes[1025];
static size_t length;
static bool mounted = true;
static bool missing, fail_write, verified;
static unsigned writes, renames;
static unsigned char pending[1025];
static size_t pending_size;
static uint32_t generation = 1;
static bool backup_present;
static unsigned char backup[1025];
static d1l_map_prefetch_status_t latest;

bool d1l_retained_blob_store_backend_state(d1l_retained_blob_store_id_t id,
    d1l_retained_blob_store_backend_state_t *out)
{
    assert(id == D1L_RETAINED_BLOB_STORE_ROUTES);
    out->enabled = mounted;
    out->generation = generation;
    return true;
}

bool d1l_map_tile_store_sd_ready(const d1l_storage_status_t *status)
{
    return status->sd_mounted;
}

bool d1l_map_tile_store_coord_valid(uint8_t z, uint32_t x, uint32_t y)
{
    return z <= 18 && x < (1U << z) && y < (1U << z);
}

esp_err_t d1l_rp2040_bridge_file_stat(const char *path,
    d1l_rp2040_file_result_t *out, uint32_t timeout)
{
    if (!strcmp(path, "map/offline-provider.bad")) {
        out->ok = true;
        out->exists = backup_present;
        return ESP_OK;
    }
    assert(mounted && timeout && !strcmp(path, D1L_MAP_PROVIDER_CONFIG_PATH));
    out->ok = true;
    out->exists = !missing;
    out->size = (uint32_t)length;
    return ESP_OK;
}

esp_err_t d1l_rp2040_bridge_file_read(const char *path, uint32_t offset,
    uint8_t *dest, size_t len, d1l_rp2040_file_result_t *out, uint32_t timeout)
{
    assert(mounted && timeout && !strcmp(path, D1L_MAP_PROVIDER_CONFIG_PATH));
    assert(offset + len <= length && len <= D1L_RP2040_FILE_CHUNK_MAX);
    memcpy(dest, bytes + offset, len);
    out->ok = true;
    out->length = (uint32_t)len;
    out->offset = offset;
    return ESP_OK;
}

esp_err_t d1l_rp2040_bridge_file_write_verified(const char *path,
    const uint8_t *data, size_t len, uint32_t crc,
    d1l_rp2040_file_continue_cb_t cb, void *context,
    d1l_rp2040_file_result_t *out, uint32_t timeout)
{
    (void)cb; (void)context; (void)out;
    assert(missing && mounted && timeout && !strcmp(path, "map/offline-provider.tmp"));
    assert(len < sizeof(pending) && crc == esp_rom_crc32_le(0U, data, (uint32_t)len));
    ++writes;
    if (fail_write) return ESP_FAIL;
    memcpy(pending, data, len);
    pending_size = len;
    verified = true;
    return ESP_OK;
}

esp_err_t d1l_rp2040_bridge_file_delete(const char *path, d1l_rp2040_file_result_t *out,
    uint32_t timeout)
{
    (void)path; (void)out; (void)timeout;
    assert(0); return ESP_FAIL;
}

esp_err_t d1l_rp2040_bridge_file_rename(const char *from, const char *to, bool replace,
    d1l_rp2040_file_result_t *out, uint32_t timeout)
{
    (void)out;
    if (!strcmp(to, "map/offline-provider.bad")) {
        assert(!replace && !backup_present && !missing);
        assert(!strcmp(from, D1L_MAP_PROVIDER_CONFIG_PATH));
        memcpy(backup, bytes, length);
        missing = backup_present = true;
        return ESP_OK;
    }
    assert(missing && verified && !replace && timeout);
    assert(!strcmp(from, "map/offline-provider.tmp") && !strcmp(to, D1L_MAP_PROVIDER_CONFIG_PATH));
    ++renames;
    memcpy(bytes, pending, pending_size);
    length = pending_size;
    missing = false;
    return ESP_OK;
}

typedef struct { bool map_location_set; } d1l_settings_t;
typedef struct {
    bool storage_sd_present, storage_sd_mounted, storage_sd_data_root_ready;
    bool storage_sd_needs_fat32, map_tile_cache_ready, map_tile_provider_configured;
    bool storage_rp2040_bridge_required, storage_direct_supported, storage_rp2040_bridge_ready;
    bool board_ready, identity_ready, radio_ready, radio_applied, radio_apply_pending, ui_ready;
    bool onboarding_complete;
    struct { bool sd_history; } release_capabilities;
} d1l_app_snapshot_t;

void d1l_storage_status(d1l_storage_status_t *out) { out->sd_mounted = mounted; }
static esp_err_t d1l_settings_public_snapshot(d1l_settings_t *out)
{
    out->map_location_set = false;
    return ESP_OK;
}
static void task_pause(void) {}
static void publish_status(const d1l_map_prefetch_status_t *status) { latest = *status; }
static void set_phase(d1l_map_prefetch_status_t *status, const char *phase, const char *message)
{
    (void)message;
    snprintf(status->phase, sizeof(status->phase), "%s", phase);
}
static void publish_waiting(const char *phase, const char *message, esp_err_t error)
{
    latest = (d1l_map_prefetch_status_t){.last_error = error};
    set_phase(&latest, phase, message);
}
#include "setup.inc"

int main(int argc, char **argv)
{
    assert(argc == 2);
    FILE *file = fopen(argv[1], "rb");
    assert(file);
    length = fread(bytes, 1, sizeof(bytes), file);
    fclose(file);
    assert(length && length < sizeof(bytes));
    d1l_app_snapshot_t screen = {
        .board_ready = true, .identity_ready = true, .radio_ready = true,
        .radio_applied = true, .ui_ready = true, .storage_rp2040_bridge_ready = true,
        .storage_rp2040_bridge_required = true, .release_capabilities.sd_history = true,
        .storage_sd_present = true, .storage_sd_mounted = true,
        .storage_sd_data_root_ready = true, .map_tile_cache_ready = true,
    };
    d1l_map_tile_provider_status_t status = {0};
    assert(!d1l_ui_first_start_map_prepared(&screen));
    run_prefetch_pass();
    d1l_map_tile_provider_status_snapshot(&status);
    assert(!strcmp(latest.phase, "location_required") && latest.sd_ready);
    assert(latest.provider_configured && !latest.eligible && !latest.network_requests);
    assert(d1l_map_tile_provider_ready(&status) && !status.error_field);
    assert(d1l_map_tile_provider_request_repair() == ESP_ERR_INVALID_STATE);
    assert(!strcmp(status.provider.source_id, "nrcan-cbmt"));
    screen.map_tile_provider_configured = d1l_map_tile_provider_ready(&status);
    assert(d1l_ui_first_start_map_prepared(&screen));

    mounted = false;
    run_prefetch_pass();
    d1l_map_tile_provider_status_snapshot(&status);
    assert(!d1l_map_tile_provider_ready(&status));
    mounted = true;
    char *flag = strstr((char *)bytes, "\"offline_storage_permitted\"");
    assert(flag && (flag = strstr(flag, "true")));
    memcpy(flag, "null", 4);
    run_prefetch_pass();
    d1l_map_tile_provider_status_snapshot(&status);
    assert(!d1l_map_tile_provider_ready(&status));
    assert(!strcmp(status.error_field, "offline_storage_permitted"));
    screen.map_tile_provider_configured = d1l_map_tile_provider_ready(&status);
    assert(!d1l_ui_first_start_map_prepared(&screen));
    screen.onboarding_complete = true;
    assert(d1l_ui_first_start_essential_ready(&screen));
    screen.radio_ready = false;
    assert(!d1l_ui_first_start_essential_ready(&screen));
    assert(!writes && !renames);
    missing = true;
    fail_write = true;
    run_prefetch_pass();
    d1l_map_tile_provider_status_snapshot(&status);
    assert(!d1l_map_tile_provider_ready(&status) && writes == 1 && !renames);
    fail_write = false;
    run_prefetch_pass();
    d1l_map_tile_provider_status_snapshot(&status);
    assert(d1l_map_tile_provider_ready(&status) && writes == 2 && renames == 1);
    bytes[0] = 0;
    run_prefetch_pass();
    d1l_map_tile_provider_status_snapshot(&status);
    assert(!d1l_map_tile_provider_ready(&status) && !strcmp(status.error_field, "embedded_nul"));
    assert(writes == 2 && renames == 1);
    assert(d1l_map_tile_provider_request_repair() == ESP_OK);
    assert(d1l_map_tile_provider_request_repair() == ESP_ERR_INVALID_STATE);
    ++generation;
    run_prefetch_pass();
    assert(!backup_present && writes == 2);
    assert(d1l_map_tile_provider_request_repair() == ESP_OK);
    bytes[1] = 0;
    run_prefetch_pass();
    assert(!backup_present && writes == 2);
    assert(d1l_map_tile_provider_request_repair() == ESP_OK);
    run_prefetch_pass();
    d1l_map_tile_provider_status_snapshot(&status);
    assert(status.repair_result == ESP_OK && d1l_map_tile_provider_ready(&status));
    assert(backup_present && !backup[0] && !backup[1] && !memcmp(backup + 2, bytes + 2, length - 2));
    assert(writes == 3 && renames == 2);
    bytes[0] = 0;
    run_prefetch_pass();
    assert(d1l_map_tile_provider_request_repair() == ESP_OK);
    run_prefetch_pass();
    d1l_map_tile_provider_status_snapshot(&status);
    assert(status.repair_result == ESP_ERR_INVALID_STATE && writes == 3 && !backup[1]);
    return 0;
}
