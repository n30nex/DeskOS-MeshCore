#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "lvgl.h"
#include "ui/ui_receive_animation.h"
#include "ui/ui_typography.h"
#include "ui/ui_first_start.h"

static uint16_t pixels[480 * 480];
static unsigned clicks;
static bool pressed;
static int pointer_y = 20;
static const char *output_dir;

static void flush(lv_disp_drv_t *driver, const lv_area_t *area, lv_color_t *colors)
{
    for (int y = area->y1; y <= area->y2; ++y)
        for (int x = area->x1; x <= area->x2; ++x)
            pixels[y * 480 + x] = colors[(y - area->y1) * (area->x2 - area->x1 + 1) + x - area->x1].full;
    lv_disp_flush_ready(driver);
}

static void tick(unsigned milliseconds)
{
    for (unsigned i = 0; i < milliseconds; i += 20) {
        lv_tick_inc(20); lv_timer_handler();
    }
}

static void capture(const char *name, unsigned frame)
{
    lv_refr_now(NULL);
    if (!output_dir) return;
    char path[512]; snprintf(path, sizeof(path), "%s/%s-%03u.rgb565", output_dir, name, frame);
    FILE *file = fopen(path, "wb"); assert(file);
    assert(fwrite(pixels, sizeof(pixels), 1, file) == 1); fclose(file);
}

static void pointer_read(lv_indev_drv_t *driver, lv_indev_data_t *data)
{
    (void)driver; data->point.x = 240; data->point.y = pointer_y;
    data->state = pressed ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}
static void clicked(lv_event_t *event) { (void)event; ++clicks; }

static void test_offline_wizard(lv_obj_t *screen)
{
    d1l_ui_first_start_controller_t wizard = {0};
    d1l_app_snapshot_t status = {
        .board_ready = true, .identity_ready = true, .radio_ready = true,
        .radio_applied = true, .ui_ready = true, .storage_rp2040_bridge_required = true,
        .storage_rp2040_bridge_ready = true, .release_capabilities.sd_history = true,
    };
    assert(d1l_ui_first_start_create(&wizard, screen));
    d1l_ui_first_start_update(&wizard, &status);
    tick(700);
    d1l_ui_first_start_update(&wizard, &status);
    assert(wizard.stage == D1L_UI_FIRST_START_NAME);
    lv_textarea_set_text(wizard.primary_textarea, "Demo Desk");
    lv_event_send(wizard.next_button, LV_EVENT_CLICKED, NULL);
    lv_event_send(wizard.skip_button, LV_EVENT_CLICKED, NULL); /* Location */
    lv_event_send(wizard.skip_button, LV_EVENT_CLICKED, NULL); /* Wi-Fi */
    lv_event_send(wizard.next_button, LV_EVENT_CLICKED, NULL); /* Radio */
    assert(wizard.stage == D1L_UI_FIRST_START_STORAGE_MAP);
    status.storage_sd_present = status.storage_sd_mounted = true;
    status.storage_sd_data_root_ready = status.map_tile_cache_ready = true;
    status.map_tile_provider_invalid = true;
    d1l_ui_first_start_update(&wizard, &status);
    tick(650); capture("setup-invalid", 0);
    assert(lv_obj_has_state(wizard.next_button, LV_STATE_DISABLED));
    /* An opacity layer could make Continue invisible while still clickable.
     * Verify visible pixels separately from LVGL state and input dispatch. */
    const uint16_t disabled = pixels[448 * 480 + 150];
    assert(disabled != pixels[412 * 480 + 150]);
    assert(!lv_obj_has_flag(wizard.skip_button, LV_OBJ_FLAG_HIDDEN));
    lv_event_send(wizard.skip_button, LV_EVENT_CLICKED, NULL);
    assert(lv_obj_has_state(wizard.next_button, LV_STATE_DISABLED));
    status.canada_maps = true;
    status.map_tile_provider_invalid = false;
    status.map_tile_provider_configured = true;
    d1l_ui_first_start_update(&wizard, &status);
    tick(650); capture("setup-ready", 0);
    assert(!lv_obj_has_state(wizard.next_button, LV_STATE_DISABLED));
    assert(pixels[448 * 480 + 150] != disabled);
    assert(pixels[448 * 480 + 150] != pixels[412 * 480 + 150]);
    pointer_y = 448; pressed = true; tick(100); pressed = false; tick(100);
    assert(wizard.stage == D1L_UI_FIRST_START_CHANNELS);
    lv_event_send(wizard.back_button, LV_EVENT_CLICKED, NULL);
    assert(lv_obj_has_state(wizard.next_button, LV_STATE_DISABLED));
    d1l_ui_first_start_update(&wizard, &status);
    lv_event_send(wizard.next_button, LV_EVENT_CLICKED, NULL);
    lv_event_send(wizard.next_button, LV_EVENT_CLICKED, NULL);
    assert(wizard.stage == D1L_UI_FIRST_START_FINISHING);
    status.onboarding_complete = true;
    d1l_ui_first_start_update(&wizard, &status);
    assert(!d1l_ui_first_start_visible(&wizard));
    lv_obj_del(wizard.overlay);
    pointer_y = 20;
}

int main(int argc, char **argv)
{
    output_dir = argc > 1 ? argv[1] : NULL;
    lv_init();
    static lv_color_t draw_pixels[480 * 48];
    static lv_disp_draw_buf_t draw;
    lv_disp_draw_buf_init(&draw, draw_pixels, NULL, 480 * 48);
    static lv_disp_drv_t display; lv_disp_drv_init(&display);
    display.hor_res = display.ver_res = 480; display.draw_buf = &draw; display.flush_cb = flush;
    lv_disp_drv_register(&display);
    static lv_indev_drv_t pointer; lv_indev_drv_init(&pointer);
    pointer.type = LV_INDEV_TYPE_POINTER; pointer.read_cb = pointer_read; lv_indev_drv_register(&pointer);
    lv_obj_t *screen = lv_scr_act();
    lv_obj_set_style_bg_color(screen, lv_color_hex(0x17191A), 0);
    test_offline_wizard(screen);
    d1l_ui_typography_set_size(1);
    test_offline_wizard(screen);
    d1l_ui_typography_set_size(0);
    lv_obj_t *title = d1l_ui_label_create(screen); lv_label_set_text(title, "DeskOS");
    lv_obj_set_style_text_color(title, lv_color_hex(0xF4F7FB), 0); lv_obj_set_pos(title, 12, 12);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_24, 0);
    lv_obj_t *button = lv_btn_create(screen); lv_obj_set_pos(button, 126, 4); lv_obj_set_size(button, 240, 38);
    lv_obj_set_style_bg_opa(button, LV_OPA_TRANSP, 0); lv_obj_set_style_shadow_width(button, 0, 0);
    lv_obj_add_event_cb(button, clicked, LV_EVENT_CLICKED, NULL);
    lv_obj_t *clock = d1l_ui_label_create(screen); lv_label_set_text(clock, "12:34");
    lv_obj_set_style_text_color(clock, lv_color_hex(0x20D9ED), 0); lv_obj_set_pos(clock, 336, 16);
    lv_obj_set_style_text_font(clock, &lv_font_montserrat_14, 0);
    lv_obj_t *lock = lv_btn_create(screen); lv_obj_set_pos(lock, 382, 0); lv_obj_set_size(lock, 86, 44);
    lv_obj_set_style_bg_color(lock, lv_color_hex(0x27323A), 0); lv_obj_set_style_shadow_width(lock, 0, 0);
    lv_obj_t *lock_text = d1l_ui_label_create(lock); lv_label_set_text(lock_text, "Lock"); lv_obj_center(lock_text);
    lv_obj_t *text = lv_textarea_create(screen); lv_obj_set_pos(text, 16, 100); lv_obj_set_size(text, 448, 100);
    lv_textarea_set_text(text, "Keep my draft"); lv_textarea_set_cursor_pos(text, 5);
    lv_group_t *group = lv_group_create(); lv_group_add_obj(group, text); lv_group_focus_obj(text);
    d1l_ui_receive_animation_t view = {0};
    assert(d1l_ui_receive_animation_create(&view, lv_layer_top(), 7, 11));
    assert(!d1l_ui_receive_animation_update(&view, 7, 11, true));
    assert(!view.active && lv_obj_has_flag(view.panel, LV_OBJ_FLAG_HIDDEN));
    assert(d1l_ui_receive_animation_update(&view, 8, 11, true));
    lv_obj_update_layout(view.panel);
    assert(view.active && view.kind == 1 && lv_obj_get_y(view.panel) < 0);
    assert(!lv_obj_has_flag(view.panel, LV_OBJ_FLAG_CLICKABLE));
    assert(!lv_obj_has_flag(view.icon, LV_OBJ_FLAG_CLICKABLE));
    assert(!lv_obj_has_flag(view.label, LV_OBJ_FLAG_CLICKABLE));
    for (unsigned frame = 0; frame < 28; ++frame) {
        tick(80); capture("group", frame);
        if (frame == 5) {
            assert(lv_obj_get_y(view.panel) == 4);
            assert(lv_group_get_focused(group) == text);
            assert(lv_textarea_get_cursor_pos(text) == 5);
            pressed = true; tick(60); pressed = false; tick(60);
            assert(clicks == 1); /* The animated banner passes touches through. */
            assert(d1l_ui_receive_animation_update(&view, 9, 11, true));
        }
    }
    assert(!view.active && lv_obj_has_flag(view.panel, LV_OBJ_FLAG_HIDDEN));
    assert(strcmp(lv_textarea_get_text(text), "Keep my draft") == 0);
    assert(!d1l_ui_receive_animation_update(&view, 9, 11, true));
    d1l_ui_typography_set_size(1);
    assert(d1l_ui_receive_animation_update(&view, 9, 12, true));
    assert(view.kind == 2 && strcmp(lv_label_get_text(view.label), "Direct message") == 0);
    for (unsigned frame = 0; frame < 28; ++frame) { tick(80); capture("dm", frame); }
    assert(!view.active);
    assert(d1l_ui_receive_animation_update(&view, 10, 12, true)); tick(400);
    assert(d1l_ui_receive_animation_update(&view, 10, 13, true));
    assert(view.kind == 3 && strcmp(lv_label_get_text(view.label), "New messages") == 0);
    tick(1880); assert(!view.active); /* Bursts never restart the deadline. */
    assert(!d1l_ui_receive_animation_update(&view, 20, 30, false));
    assert(!d1l_ui_receive_animation_update(&view, 20, 30, true));
    assert(!d1l_ui_receive_animation_update(&view, 0, 0, true)); /* Counter reset. */
    view.groups_seen = UINT32_MAX;
    assert(d1l_ui_receive_animation_update(&view, 0, 0, true)); /* Real wrap. */
    assert(!d1l_ui_receive_animation_update(&view, 0, 1, false));
    assert(!view.active && lv_obj_has_flag(view.panel, LV_OBJ_FLAG_HIDDEN));
    assert(d1l_ui_receive_animation_update(&view, 1, 1, true));
    lv_obj_del(view.panel); tick(2400);
    assert(!view.panel && !view.active);
    assert(d1l_ui_receive_animation_create(&view, lv_layer_top(), 5, 5));
    assert(!d1l_ui_receive_animation_update(&view, 5, 5, true));
    assert(d1l_ui_receive_animation_update(&view, 5, 6, true));
    d1l_ui_receive_animation_destroy(&view); tick(2400);
    assert(!view.panel && !view.active);
    assert(d1l_ui_receive_animation_create(&view, lv_layer_top(), 30, 40));
    d1l_ui_receive_animation_set_presentation(&view, true);
    assert(!d1l_ui_receive_animation_update(&view, 30, 40, true));
    assert(d1l_ui_receive_animation_update(&view, 31, 40, true));
    const char *public_text = "Hello radio club! This message arrived from another radio.\nCaf\xc3\xa9 after the presentation?";
    d1l_ui_receive_animation_set_message(&view, false, "Public", "VE3ABC", public_text);
    tick(400); capture("presentation-group", 0);
    assert(lv_obj_get_y(view.panel) == 60 && lv_obj_get_width(view.panel) == 456);
    assert(strcmp(lv_label_get_text(view.message), public_text) == 0);
    assert(lv_obj_get_style_text_font(view.message, 0)->line_height >= 24);
    tick(4000); assert(view.active);
    assert(d1l_ui_receive_animation_update(&view, 31, 41, true));
    d1l_ui_receive_animation_set_message(&view, true, "Direct message", "VE3XYZ", "Your large-format display looks great from here!");
    tick(400); capture("presentation-dm", 0);
    assert(strcmp(lv_label_get_text(view.label), "Direct message") == 0);
    tick(4000); assert(view.active); /* The newest message gets a full read interval. */
    pointer_y = 200; pressed = true; tick(60); pressed = false; tick(60);
    assert(!view.active && clicks == 1); /* Tap dismisses; no action underneath. */
    assert(lv_label_get_text(view.message)[0] == '\0');
    assert(d1l_ui_receive_animation_update(&view, 32, 41, true));
    d1l_ui_receive_animation_set_message(&view, false, "#test", "VE3ABC", "A second channel also gets a large alert.");
    tick(400); capture("presentation-channel", 0);
    assert(!d1l_ui_receive_animation_update(&view, 32, 42, false));
    assert(!view.active && lv_label_get_text(view.sender)[0] == '\0');
    d1l_ui_receive_animation_set_presentation(&view, false);
    assert(!view.presentation && !lv_obj_has_flag(view.panel, LV_OBJ_FLAG_CLICKABLE));
    assert(!d1l_ui_receive_animation_update(&view, 32, 42, true));
    assert(d1l_ui_receive_animation_update(&view, 33, 42, true));
    d1l_ui_receive_animation_set_message(&view, true, "Direct message", "Private name", "Keep this out of ordinary alerts");
    assert(lv_label_get_text(view.sender)[0] == '\0' && lv_label_get_text(view.message)[0] == '\0');
    assert(strcmp(lv_label_get_text(view.label), "Group message") == 0);
    d1l_ui_receive_animation_set_presentation(&view, true);
    assert(d1l_ui_receive_animation_update(&view, 34, 42, true));
    d1l_ui_receive_animation_set_message(&view, false, "Public", "VE3ABC", "This preview clears after its reading interval.");
    tick(6540);
    assert(!view.active && lv_label_get_text(view.sender)[0] == '\0' && lv_label_get_text(view.message)[0] == '\0');
    assert(strcmp(lv_textarea_get_text(text), "Keep my draft") == 0);
    assert(lv_group_get_focused(group) == text && lv_textarea_get_cursor_pos(text) == 5);
    d1l_ui_receive_animation_destroy(&view);
    puts("native receive animation: timing, bursts, suppression, touch and lifecycle passed");
    return 0;
}
