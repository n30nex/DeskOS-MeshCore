#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"

#include "storage/storage_status.h"

#define D1L_MAP_PROVIDER_SOURCE_ID_MAX 24U
#define D1L_MAP_PROVIDER_URL_MAX 192U
#define D1L_MAP_PROVIDER_ATTRIBUTION_MAX 64U
#define D1L_MAP_PROVIDER_LICENSE_URL_MAX 128U
#define D1L_MAP_PROVIDER_CONFIG_PATH "map/offline-provider.json"
#define D1L_MAP_PROVIDER_CONFIG_MAX_BYTES 1024U
#define D1L_MAP_PROVIDER_REQUEST_INTERVAL_DEFAULT_MS 250U
#define D1L_MAP_PROVIDER_REQUEST_INTERVAL_MIN_MS 100U
#define D1L_MAP_PROVIDER_REQUEST_INTERVAL_MAX_MS 5000U
#define D1L_MAP_PROVIDER_CACHE_BUDGET_DEFAULT_MB 18432U
#define D1L_MAP_PROVIDER_CACHE_BUDGET_MIN_MB 256U
#define D1L_MAP_PROVIDER_CACHE_BUDGET_MAX_MB 24576U

typedef struct {
    char source_id[D1L_MAP_PROVIDER_SOURCE_ID_MAX + 1U];
    char url_template[D1L_MAP_PROVIDER_URL_MAX + 1U];
    char attribution[D1L_MAP_PROVIDER_ATTRIBUTION_MAX + 1U];
    char license_url[D1L_MAP_PROVIDER_LICENSE_URL_MAX + 1U];
    bool configured;
    bool network_fetch_allowed;
    bool offline_storage_permitted;
    bool background_prefetch_permitted;
    uint8_t max_zoom;
    uint32_t average_tile_bytes;
    uint32_t minimum_request_interval_ms;
    uint32_t cache_budget_mb;
} d1l_map_tile_provider_t;

typedef struct {
    d1l_map_tile_provider_t provider;
    esp_err_t last_refresh_result;
    uint32_t refresh_generation;
    const char *error_field;  /* Static field name only, never a value from SD. */
    uint32_t config_bytes;
    bool repair_requested;
    esp_err_t repair_result;
    const char *repair_stage;
    bool repeated_invalid_read;
    uint32_t default_bytes_matching;
} d1l_map_tile_provider_status_t;

static inline bool d1l_map_tile_provider_ready(const d1l_map_tile_provider_status_t *status)
{
    return status->refresh_generation > 0U && status->last_refresh_result == ESP_OK &&
           status->provider.configured && status->provider.offline_storage_permitted;
}

void d1l_map_tile_provider_builtin(d1l_map_tile_provider_t *out_provider);
void d1l_map_tile_provider_snapshot(d1l_map_tile_provider_t *out_provider);
void d1l_map_tile_provider_status_snapshot(
    d1l_map_tile_provider_status_t *out_status);
/* USB confirmation only. The sole map worker revalidates the same invalid file. */
esp_err_t d1l_map_tile_provider_request_repair(void);
bool d1l_map_tile_provider_uses_osm_standard(
    const d1l_map_tile_provider_t *provider);
esp_err_t d1l_map_tile_provider_refresh(
    const d1l_storage_status_t *storage);
bool d1l_map_tile_provider_path(
    const d1l_map_tile_provider_t *provider,
    uint8_t z,
    uint32_t x,
    uint32_t y,
    char *dest,
    size_t dest_size);
bool d1l_map_tile_provider_attribution_path(
    const d1l_map_tile_provider_t *provider,
    bool temporary,
    char *dest,
    size_t dest_size);
