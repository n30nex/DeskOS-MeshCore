#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "map/map_prefetch_service.h"
#include "storage/map_tile_store.h"
#include "esp_rom_crc.h"
#include "hal/display_preferences.h"

static unsigned char bytes[1025];
static size_t length;
static bool mounted = true;
static bool missing, fail_write, verified;
static unsigned writes, renames;
static unsigned char pending[1025];
static size_t pending_size;
static bool canada;
static unsigned reads;
static d1l_map_prefetch_status_t latest;

esp_err_t d1l_display_preferences_get_canada_maps(bool *enabled)
{
    *enabled = canada;
    return ESP_OK;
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
    ++reads;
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
#include "storage/retained_store_scheduler.h"
static bool drafts_pending;
static void d1l_draft_store_observe(d1l_retained_store_observation_t *out)
{
    out->reconcile_pending = drafts_pending;
}
#include "setup.inc"

int main(int argc, char **argv)
{
    assert(argc == 2);
    assert(!waiting_for_drafts(0));
    drafts_pending = true;
    assert(waiting_for_drafts(1));
    assert(waiting_for_drafts(INT64_C(119999999)));
    assert(!waiting_for_drafts(INT64_C(120000000)));
    drafts_pending = false;
    assert(!waiting_for_drafts(INT64_C(10000000)));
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
    bytes[1] = 0;
    run_prefetch_pass();
    d1l_map_tile_provider_status_snapshot(&status);
    assert(status.inconsistent_reads && !d1l_map_tile_provider_ready(&status));
    const unsigned card_reads = reads;
    canada = true;
    d1l_map_tile_provider_invalidate();
    run_prefetch_pass();
    d1l_map_tile_provider_status_snapshot(&status);
    assert(d1l_map_tile_provider_ready(&status) && status.provider.from_firmware);
    assert(!strcmp(status.provider.source_id, "nrcan-cbmt"));
    assert(reads == card_reads && !bytes[0] && !bytes[1] && writes == 2 && renames == 1);
    mounted = false;
    run_prefetch_pass();
    d1l_map_tile_provider_status_snapshot(&status);
    assert(!d1l_map_tile_provider_ready(&status));
    mounted = true;
    canada = false;
    d1l_map_tile_provider_invalidate();
    run_prefetch_pass();
    d1l_map_tile_provider_status_snapshot(&status);
    assert(!d1l_map_tile_provider_ready(&status) && reads > card_reads);
    assert(!bytes[0] && !bytes[1] && writes == 2 && renames == 1);
    return 0;
}
