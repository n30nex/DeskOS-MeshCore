#include "display_preferences.h"

#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "nvs.h"

#define D1L_DISPLAY_PREFERENCES_NAMESPACE "d1l_display"

static SemaphoreHandle_t s_lock;
static d1l_display_preferences_t s_preferences = {
    .brightness_percent = D1L_DISPLAY_BRIGHTNESS_DEFAULT,
    .timeout_seconds = D1L_DISPLAY_TIMEOUT_DEFAULT_SECONDS,
    .notification_mode = D1L_NOTIFICATION_MODE_PULSE,
};
static bool s_initialized;

static bool brightness_valid(uint8_t percent)
{
    return percent >= 10U && percent <= 100U;
}

bool d1l_display_timeout_valid(uint16_t seconds)
{
    return seconds == 0U || seconds == 30U || seconds == 60U ||
           seconds == 120U || seconds == 300U ||
           seconds == D1L_DISPLAY_TIMEOUT_DEFAULT_SECONDS;
}

uint16_t d1l_display_timeout_next(uint16_t seconds)
{
    const uint16_t choices[] = {0U, 30U, 60U, 120U, 300U,
                               D1L_DISPLAY_TIMEOUT_DEFAULT_SECONDS};
    for (size_t i = 0U; i < sizeof(choices) / sizeof(choices[0]) - 1U; ++i) {
        if (seconds == choices[i]) return choices[i + 1U];
    }
    return 0U;
}

static bool notification_mode_valid(d1l_notification_mode_t mode)
{
    return mode >= D1L_NOTIFICATION_MODE_OFF &&
           mode <= D1L_NOTIFICATION_MODE_QUIET_HOURS;
}

const char *d1l_notification_mode_name(d1l_notification_mode_t mode)
{
    switch (mode) {
    case D1L_NOTIFICATION_MODE_OFF:
        return "off";
    case D1L_NOTIFICATION_MODE_PULSE:
        return "pulse";
    case D1L_NOTIFICATION_MODE_QUIET_HOURS:
        return "quiet_22_07";
    default:
        return "invalid";
    }
}

static esp_err_t save_locked(void)
{
    nvs_handle_t handle = 0U;
    esp_err_t ret = nvs_open(
        D1L_DISPLAY_PREFERENCES_NAMESPACE, NVS_READWRITE, &handle);
    if (ret == ESP_OK) {
        ret = nvs_set_u8(handle, "brightness",
                         s_preferences.brightness_percent);
    }
    if (ret == ESP_OK) {
        ret = nvs_set_u16(handle, "timeout",
                          s_preferences.timeout_seconds);
    }
    if (ret == ESP_OK) {
        ret = nvs_set_u8(handle, "notify",
                         (uint8_t)s_preferences.notification_mode);
    }
    if (ret == ESP_OK) {
        ret = nvs_commit(handle);
    }
    if (handle != 0U) {
        nvs_close(handle);
    }
    return ret;
}

esp_err_t d1l_display_preferences_init(void)
{
    if (!s_lock) {
        s_lock = xSemaphoreCreateMutex();
        if (!s_lock) {
            return ESP_ERR_NO_MEM;
        }
    }
    if (xSemaphoreTake(s_lock, pdMS_TO_TICKS(1000U)) != pdTRUE) {
        return ESP_ERR_TIMEOUT;
    }
    if (s_initialized) {
        xSemaphoreGive(s_lock);
        return ESP_OK;
    }

    d1l_display_preferences_t loaded = s_preferences;
    nvs_handle_t handle = 0U;
    esp_err_t ret = nvs_open(
        D1L_DISPLAY_PREFERENCES_NAMESPACE, NVS_READONLY, &handle);
    if (ret == ESP_OK) {
        uint8_t mode = (uint8_t)loaded.notification_mode;
        const esp_err_t brightness_ret =
            nvs_get_u8(handle, "brightness", &loaded.brightness_percent);
        const esp_err_t timeout_ret =
            nvs_get_u16(handle, "timeout", &loaded.timeout_seconds);
        const esp_err_t mode_ret = nvs_get_u8(handle, "notify", &mode);
        uint8_t daylight_saving = 0U;
        const esp_err_t text_ret = nvs_get_u8(handle, "text_size", &loaded.text_size);
        const esp_err_t dst_ret = nvs_get_u8(handle, "dst", &daylight_saving);
        const esp_err_t keyboard_ret = nvs_get_u8(handle, "keyboard", &loaded.keyboard_layout);
        uint8_t presentation = 0U;
        const esp_err_t presentation_ret = nvs_get_u8(handle, "present", &presentation);
        loaded.presentation_mode = presentation == 1U;
        uint8_t canada_maps = 0U;
        const esp_err_t maps_ret = nvs_get_u8(handle, "map_canada", &canada_maps);
        loaded.canada_maps = maps_ret == ESP_OK && canada_maps == 1U;
        loaded.daylight_saving = (d1l_daylight_saving_t)daylight_saving;
        nvs_close(handle);
        if (brightness_ret != ESP_OK &&
            brightness_ret != ESP_ERR_NVS_NOT_FOUND) {
            ret = brightness_ret;
        } else if (timeout_ret != ESP_OK &&
                   timeout_ret != ESP_ERR_NVS_NOT_FOUND) {
            ret = timeout_ret;
        } else if (mode_ret != ESP_OK &&
                   mode_ret != ESP_ERR_NVS_NOT_FOUND) {
            ret = mode_ret;
        } else if (text_ret != ESP_OK && text_ret != ESP_ERR_NVS_NOT_FOUND) {
            ret = text_ret;
        } else if (dst_ret != ESP_OK && dst_ret != ESP_ERR_NVS_NOT_FOUND) {
            ret = dst_ret;
        } else if (keyboard_ret != ESP_OK && keyboard_ret != ESP_ERR_NVS_NOT_FOUND) {
            ret = keyboard_ret;
        } else if (presentation_ret != ESP_OK && presentation_ret != ESP_ERR_NVS_NOT_FOUND) {
            ret = presentation_ret;
        } else if (maps_ret != ESP_OK && maps_ret != ESP_ERR_NVS_NOT_FOUND) {
            ret = maps_ret;
        } else {
            loaded.notification_mode = (d1l_notification_mode_t)mode;
            ret = ESP_OK;
        }
    } else if (ret == ESP_ERR_NVS_NOT_FOUND) {
        ret = ESP_OK;
    }

    /* New keys are independent of the identity/settings envelope, so an
     * older recovery image can still read all of its original preferences. */
    if (loaded.text_size > 1U) loaded.text_size = 0U;
    if (loaded.keyboard_layout >= D1L_KEYBOARD_LAYOUT_COUNT) loaded.keyboard_layout = 0U;
    if (loaded.daylight_saving > D1L_DAYLIGHT_SAVING_EUROPE) {
        loaded.daylight_saving = D1L_DAYLIGHT_SAVING_OFF;
    }
    if (ret == ESP_OK &&
        (!brightness_valid(loaded.brightness_percent) ||
         !d1l_display_timeout_valid(loaded.timeout_seconds) ||
         !notification_mode_valid(loaded.notification_mode))) {
        loaded = (d1l_display_preferences_t) {
            .brightness_percent = D1L_DISPLAY_BRIGHTNESS_DEFAULT,
            .timeout_seconds = D1L_DISPLAY_TIMEOUT_DEFAULT_SECONDS,
            .notification_mode = D1L_NOTIFICATION_MODE_PULSE,
        };
        ret = save_locked();
    }
    if (ret == ESP_OK) {
        s_preferences = loaded;
        s_initialized = true;
    }
    xSemaphoreGive(s_lock);
    return ret;
}

void d1l_display_preferences_get(d1l_display_preferences_t *out_preferences)
{
    if (!out_preferences) {
        return;
    }
    if (!s_lock ||
        xSemaphoreTake(s_lock, pdMS_TO_TICKS(100U)) != pdTRUE) {
        *out_preferences = (d1l_display_preferences_t) {
            .brightness_percent = D1L_DISPLAY_BRIGHTNESS_DEFAULT,
            .timeout_seconds = D1L_DISPLAY_TIMEOUT_DEFAULT_SECONDS,
            .notification_mode = D1L_NOTIFICATION_MODE_PULSE,
        };
        return;
    }
    *out_preferences = s_preferences;
    xSemaphoreGive(s_lock);
}

esp_err_t d1l_display_preferences_set_brightness(uint8_t percent)
{
    if (!brightness_valid(percent) || !s_lock) {
        return !brightness_valid(percent) ? ESP_ERR_INVALID_ARG :
                                            ESP_ERR_INVALID_STATE;
    }
    if (xSemaphoreTake(s_lock, pdMS_TO_TICKS(1000U)) != pdTRUE) {
        return ESP_ERR_TIMEOUT;
    }
    const uint8_t previous = s_preferences.brightness_percent;
    s_preferences.brightness_percent = percent;
    const esp_err_t ret = save_locked();
    if (ret != ESP_OK) {
        s_preferences.brightness_percent = previous;
    }
    xSemaphoreGive(s_lock);
    return ret;
}

esp_err_t d1l_display_preferences_set_timeout(uint16_t seconds)
{
    if (!d1l_display_timeout_valid(seconds) || !s_lock) {
        return !d1l_display_timeout_valid(seconds) ? ESP_ERR_INVALID_ARG :
                                                     ESP_ERR_INVALID_STATE;
    }
    if (xSemaphoreTake(s_lock, pdMS_TO_TICKS(1000U)) != pdTRUE) {
        return ESP_ERR_TIMEOUT;
    }
    const uint16_t previous = s_preferences.timeout_seconds;
    s_preferences.timeout_seconds = seconds;
    const esp_err_t ret = save_locked();
    if (ret != ESP_OK) {
        s_preferences.timeout_seconds = previous;
    }
    xSemaphoreGive(s_lock);
    return ret;
}

esp_err_t d1l_display_preferences_set_notification_mode(
    d1l_notification_mode_t mode)
{
    if (!notification_mode_valid(mode) || !s_lock) {
        return !notification_mode_valid(mode) ? ESP_ERR_INVALID_ARG :
                                                ESP_ERR_INVALID_STATE;
    }
    if (xSemaphoreTake(s_lock, pdMS_TO_TICKS(1000U)) != pdTRUE) {
        return ESP_ERR_TIMEOUT;
    }
    const d1l_notification_mode_t previous = s_preferences.notification_mode;
    s_preferences.notification_mode = mode;
    const esp_err_t ret = save_locked();
    if (ret != ESP_OK) {
        s_preferences.notification_mode = previous;
    }
    xSemaphoreGive(s_lock);
    return ret;
}

static esp_err_t save_display_byte(const char *key, uint8_t value)
{
    nvs_handle_t handle = 0U;
    esp_err_t ret = nvs_open(D1L_DISPLAY_PREFERENCES_NAMESPACE, NVS_READWRITE, &handle);
    if (ret == ESP_OK) ret = nvs_set_u8(handle, key, value);
    if (ret == ESP_OK) ret = nvs_commit(handle);
    if (handle) nvs_close(handle);
    return ret;
}

esp_err_t d1l_display_preferences_get_canada_maps(bool *enabled)
{
    if (!enabled) return ESP_ERR_INVALID_ARG;
    if (!s_initialized || !s_lock) return ESP_ERR_INVALID_STATE;
    if (xSemaphoreTake(s_lock, pdMS_TO_TICKS(100U)) != pdTRUE) return ESP_ERR_TIMEOUT;
    *enabled = s_preferences.canada_maps;
    xSemaphoreGive(s_lock);
    return ESP_OK;
}

esp_err_t d1l_display_preferences_set_canada_maps(bool enabled)
{
    if (!s_initialized || !s_lock) return ESP_ERR_INVALID_STATE;
    if (xSemaphoreTake(s_lock, pdMS_TO_TICKS(1000U)) != pdTRUE) return ESP_ERR_TIMEOUT;
    const esp_err_t ret = save_display_byte("map_canada", enabled ? 1U : 0U);
    if (ret == ESP_OK) s_preferences.canada_maps = enabled;
    xSemaphoreGive(s_lock);
    return ret;
}

esp_err_t d1l_display_preferences_set_presentation_mode(bool enabled)
{
    if (!s_initialized || !s_lock) return ESP_ERR_INVALID_STATE;
    if (xSemaphoreTake(s_lock, pdMS_TO_TICKS(1000U)) != pdTRUE) return ESP_ERR_TIMEOUT;
    const esp_err_t ret = save_display_byte("present", enabled ? 1U : 0U);
    if (ret == ESP_OK) s_preferences.presentation_mode = enabled;
    xSemaphoreGive(s_lock);
    return ret;
}

const char *d1l_keyboard_layout_name(uint8_t layout)
{
    static const char *names[] = {"QWERTY", "AZERTY", "QWERTZ"};
    return layout < D1L_KEYBOARD_LAYOUT_COUNT ? names[layout] : "QWERTY";
}

esp_err_t d1l_display_preferences_set_keyboard_layout(uint8_t layout)
{
    if (layout >= D1L_KEYBOARD_LAYOUT_COUNT) return ESP_ERR_INVALID_ARG;
    if (!s_initialized || !s_lock) return ESP_ERR_INVALID_STATE;
    if (xSemaphoreTake(s_lock, pdMS_TO_TICKS(1000U)) != pdTRUE) return ESP_ERR_TIMEOUT;
    const esp_err_t ret = save_display_byte("keyboard", layout);
    if (ret == ESP_OK) s_preferences.keyboard_layout = layout;
    xSemaphoreGive(s_lock);
    return ret;
}

esp_err_t d1l_display_preferences_set_text_size(uint8_t size)
{
    if (size > 1U) return ESP_ERR_INVALID_ARG;
    if (!s_initialized || !s_lock) return ESP_ERR_INVALID_STATE;
    if (xSemaphoreTake(s_lock, pdMS_TO_TICKS(1000U)) != pdTRUE) return ESP_ERR_TIMEOUT;
    const esp_err_t ret = save_display_byte("text_size", size);
    if (ret == ESP_OK) s_preferences.text_size = size;
    xSemaphoreGive(s_lock);
    return ret;
}

esp_err_t d1l_display_preferences_set_daylight_saving(d1l_daylight_saving_t rule)
{
    if (rule < D1L_DAYLIGHT_SAVING_OFF || rule > D1L_DAYLIGHT_SAVING_EUROPE) {
        return ESP_ERR_INVALID_ARG;
    }
    if (!s_initialized || !s_lock) return ESP_ERR_INVALID_STATE;
    if (xSemaphoreTake(s_lock, pdMS_TO_TICKS(1000U)) != pdTRUE) return ESP_ERR_TIMEOUT;
    const esp_err_t ret = save_display_byte("dst", (uint8_t)rule);
    if (ret == ESP_OK) s_preferences.daylight_saving = rule;
    xSemaphoreGive(s_lock);
    return ret;
}
