#include "race_screen.h"
#include "../ui/theme.h"
#include "../widgets/rpm_bar.h"
#include "../telemetry.h"
#include <stdio.h>

// -----------------------------------------------------------------------------
// Widget handles kept for the update pass.
// -----------------------------------------------------------------------------
static RpmBar    s_rpm;
static lv_obj_t *s_gear;
static lv_obj_t *s_speed;
static lv_obj_t *s_pos;
static lv_obj_t *s_lap;
static lv_obj_t *s_fuel;
static lv_obj_t *s_temp;
static lv_obj_t *s_last;
static lv_obj_t *s_best;
static lv_obj_t *s_delta;
static lv_obj_t *s_pit;
static lv_obj_t *s_drs;
static lv_obj_t *s_tc;
static lv_obj_t *s_abs;

// small helper: a value label with an optional caption above it
static lv_obj_t *make_label(lv_obj_t *parent, lv_coord_t x, lv_coord_t y,
                            lv_coord_t w, const lv_font_t *font,
                            lv_color_t color, lv_text_align_t align,
                            const char *text)
{
    lv_obj_t *l = lv_label_create(parent);
    lv_obj_set_pos(l, x, y);
    lv_obj_set_width(l, w);
    lv_obj_set_style_text_font(l, font, 0);
    lv_obj_set_style_text_color(l, color, 0);
    lv_obj_set_style_text_align(l, align, 0);
    lv_label_set_text(l, text);
    return l;
}

static lv_obj_t *make_panel(lv_obj_t *parent, lv_coord_t x, lv_coord_t y,
                            lv_coord_t w, lv_coord_t h)
{
    lv_obj_t *p = lv_obj_create(parent);
    lv_obj_remove_style_all(p);
    lv_obj_set_pos(p, x, y);
    lv_obj_set_size(p, w, h);
    lv_obj_set_style_bg_color(p, COL_PANEL, 0);
    lv_obj_set_style_bg_opa(p, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(p, COL_PANEL_LINE, 0);
    lv_obj_set_style_border_width(p, 1, 0);
    lv_obj_set_style_radius(p, 4, 0);
    lv_obj_clear_flag(p, LV_OBJ_FLAG_SCROLLABLE);
    return p;
}

static lv_obj_t *make_pill(lv_obj_t *parent, lv_coord_t x, lv_coord_t y,
                           const char *text, lv_color_t color)
{
    lv_obj_t *p = lv_obj_create(parent);
    lv_obj_remove_style_all(p);
    lv_obj_set_pos(p, x, y);
    lv_obj_set_size(p, 52, 26);
    lv_obj_set_style_radius(p, 4, 0);
    lv_obj_set_style_bg_color(p, COL_PANEL_LINE, 0);
    lv_obj_set_style_bg_opa(p, LV_OPA_COVER, 0);
    lv_obj_clear_flag(p, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *l = lv_label_create(p);
    lv_obj_center(l);
    lv_obj_set_style_text_font(l, FONT_S, 0);
    lv_obj_set_style_text_color(l, color, 0);
    lv_label_set_text(l, text);
    return p;
}

void race_screen_build(lv_obj_t *root)
{
    // Top: RPM / shift-light bar spanning full width.
    s_rpm = rpm_bar_create(root, 6, 6, 468, 22);

    // Center block: big gear + speed.
    s_gear = make_label(root, 190, 70, 100, FONT_HUGE, COL_TEXT,
                        LV_TEXT_ALIGN_CENTER, "N");
    s_speed = make_label(root, 170, 140, 140, FONT_XL, COL_ACCENT,
                         LV_TEXT_ALIGN_CENTER, "0");
    make_label(root, 170, 190, 140, FONT_S, COL_TEXT_DIM,
               LV_TEXT_ALIGN_CENTER, "KM/H");

    // Left panel: position + lap.
    make_panel(root, 6, 36, 150, 120);
    make_label(root, 12, 42, 138, FONT_S, COL_TEXT_DIM, LV_TEXT_ALIGN_LEFT, "POS");
    s_pos = make_label(root, 12, 56, 138, FONT_L, COL_TEXT, LV_TEXT_ALIGN_LEFT, "-/-");
    make_label(root, 12, 100, 138, FONT_S, COL_TEXT_DIM, LV_TEXT_ALIGN_LEFT, "LAP");
    s_lap = make_label(root, 12, 114, 138, FONT_M, COL_TEXT, LV_TEXT_ALIGN_LEFT, "-/-");

    // Right panel: fuel + temps.
    make_panel(root, 324, 36, 150, 120);
    make_label(root, 330, 42, 138, FONT_S, COL_TEXT_DIM, LV_TEXT_ALIGN_LEFT, "FUEL");
    s_fuel = make_label(root, 330, 56, 138, FONT_L, COL_TEXT, LV_TEXT_ALIGN_LEFT, "--");
    make_label(root, 330, 100, 138, FONT_S, COL_TEXT_DIM, LV_TEXT_ALIGN_LEFT, "H2O / OIL");
    s_temp = make_label(root, 330, 114, 138, FONT_M, COL_TEXT, LV_TEXT_ALIGN_LEFT, "-- / --");

    // Bottom timing row.
    make_panel(root, 6, 208, 468, 58);
    make_label(root, 16, 214, 150, FONT_S, COL_TEXT_DIM, LV_TEXT_ALIGN_LEFT, "LAST");
    s_last = make_label(root, 16, 230, 150, FONT_M, COL_TEXT, LV_TEXT_ALIGN_LEFT, "--:--.---");
    make_label(root, 170, 214, 150, FONT_S, COL_TEXT_DIM, LV_TEXT_ALIGN_LEFT, "BEST");
    s_best = make_label(root, 170, 230, 150, FONT_M, COL_PURPLE, LV_TEXT_ALIGN_LEFT, "--:--.---");
    make_label(root, 330, 214, 138, FONT_S, COL_TEXT_DIM, LV_TEXT_ALIGN_RIGHT, "DELTA");
    s_delta = make_label(root, 330, 230, 138, FONT_M, COL_GREEN, LV_TEXT_ALIGN_RIGHT, "+0.000");

    // Assist / status pills (top-center row under the bar).
    s_tc  = make_pill(root, 168, 36, "TC 0", COL_YELLOW);
    s_abs = make_pill(root, 224, 36, "ABS 0", COL_ORANGE);
    s_drs = make_pill(root, 280, 36, "DRS", COL_TEXT_DIM);
    s_pit = make_pill(root, 214, 176, "PIT", COL_RED);
    lv_obj_add_flag(s_pit, LV_OBJ_FLAG_HIDDEN);
}

void race_screen_update()
{
    const Telemetry &t = g_tel;
    char buf[24];

    rpm_bar_update(s_rpm, t.rpm, t.rpm_max, t.rpm_shift);

    if (t.gear < 0)      lv_label_set_text(s_gear, "R");
    else if (t.gear == 0) lv_label_set_text(s_gear, "N");
    else { snprintf(buf, sizeof(buf), "%d", t.gear); lv_label_set_text(s_gear, buf); }

    snprintf(buf, sizeof(buf), "%d", t.speed);          lv_label_set_text(s_speed, buf);
    snprintf(buf, sizeof(buf), "%d/%d", t.position, t.positions_total); lv_label_set_text(s_pos, buf);
    snprintf(buf, sizeof(buf), "%d/%d", t.lap, t.laps_total);           lv_label_set_text(s_lap, buf);
    snprintf(buf, sizeof(buf), "%.1f L", t.fuel);       lv_label_set_text(s_fuel, buf);
    snprintf(buf, sizeof(buf), "%d / %d", t.water_temp, t.oil_temp);    lv_label_set_text(s_temp, buf);

    lv_label_set_text(s_last, t.last_lap);
    lv_label_set_text(s_best, t.best_lap);
    lv_label_set_text(s_delta, t.delta);

    lv_label_set_text(lv_obj_get_child(s_tc, 0),  (snprintf(buf, sizeof(buf), "TC %d",  t.tc),  buf));
    lv_label_set_text(lv_obj_get_child(s_abs, 0), (snprintf(buf, sizeof(buf), "ABS %d", t.abs), buf));

    lv_obj_set_style_bg_color(s_drs, t.drs ? COL_GREEN : COL_PANEL_LINE, 0);
    if (t.pit_limiter) lv_obj_clear_flag(s_pit, LV_OBJ_FLAG_HIDDEN);
    else               lv_obj_add_flag(s_pit, LV_OBJ_FLAG_HIDDEN);
}
