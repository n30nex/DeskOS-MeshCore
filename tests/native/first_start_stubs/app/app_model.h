#pragma once
#include <assert.h>
#include <stdbool.h>
#include <string.h>
#include "esp_err.h"

#define D1L_NODE_NAME_LEN 32
#define D1L_NODE_NAME_FACTORY_DEFAULT "DeskOS"
#define D1L_WIFI_SSID_LEN 33
#define D1L_WIFI_PASSWORD_LEN 65

typedef struct {
    bool storage_sd_present, storage_sd_mounted, storage_sd_data_root_ready;
    bool storage_sd_needs_fat32, map_tile_cache_ready, map_tile_provider_configured;
    bool storage_rp2040_bridge_required, storage_direct_supported, storage_rp2040_bridge_ready;
    bool board_ready, identity_ready, radio_ready, radio_applied, radio_apply_pending, ui_ready;
    bool onboarding_complete, map_tile_provider_invalid, canada_maps;
    const char *storage_sd_state;
    struct { bool sd_history; } release_capabilities;
} d1l_app_snapshot_t;

typedef struct {
    unsigned frequency_hz, bandwidth_tenths_khz, spreading_factor, coding_rate;
} d1l_app_radio_profile_edit_t;

static inline const char *esp_err_to_name(int error) { (void)error; return "error"; }
static inline bool d1l_settings_node_name_valid(const char *name) { return *name != 0; }
static inline int d1l_app_model_set_canada_maps(bool enabled) { assert(enabled); return ESP_OK; }
static inline int d1l_app_model_set_wifi_enabled(bool enabled) { assert(!enabled); return ESP_OK; }
static inline void d1l_app_model_default_radio_profile(d1l_app_radio_profile_edit_t *p)
{
    *p = (d1l_app_radio_profile_edit_t){910525000, 625, 7, 5};
}
static inline int d1l_app_model_save_radio_profile(d1l_app_radio_profile_edit_t *p)
{
    assert(p->frequency_hz == 910525000);
    return ESP_OK;
}
static inline int d1l_app_model_complete_onboarding(const char *name)
{
    assert(!strcmp(name, "Demo Desk"));
    return ESP_OK;
}
#define d1l_app_model_set_map_location(a, b) (assert(0), ESP_FAIL)
#define d1l_app_model_clear_map_location() (assert(0), ESP_FAIL)
#define d1l_app_model_save_wifi_profile(a, b) (assert(0), ESP_FAIL)
