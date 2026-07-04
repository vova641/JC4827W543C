#include "rpm_bar.h"
#include "../ui/theme.h"
#include <Arduino.h>

RpmBar rpm_bar_create(lv_obj_t *parent, lv_coord_t x, lv_coord_t y,
                      lv_coord_t w, lv_coord_t h)
{
    RpmBar bar;
    bar.cont = lv_obj_create(parent);
    lv_obj_remove_style_all(bar.cont);
    lv_obj_set_pos(bar.cont, x, y);
    lv_obj_set_size(bar.cont, w, h);
    lv_obj_clear_flag(bar.cont, LV_OBJ_FLAG_SCROLLABLE);

    const int gap = 3;
    const int seg_w = (w - gap * (RpmBar::SEGMENTS - 1)) / RpmBar::SEGMENTS;

    for (int i = 0; i < RpmBar::SEGMENTS; i++) {
        lv_obj_t *s = lv_obj_create(bar.cont);
        lv_obj_remove_style_all(s);
        lv_obj_set_size(s, seg_w, h);
        lv_obj_set_pos(s, i * (seg_w + gap), 0);
        lv_obj_set_style_radius(s, 2, 0);
        lv_obj_set_style_bg_opa(s, LV_OPA_COVER, 0);
        lv_obj_set_style_bg_color(s, COL_PANEL_LINE, 0);
        bar.seg[i] = s;
    }
    return bar;
}

static lv_color_t seg_color(int idx, int total)
{
    float frac = (float)idx / total;
    if (frac < 0.55f) return COL_GREEN;
    if (frac < 0.80f) return COL_YELLOW;
    return COL_RED;
}

void rpm_bar_update(RpmBar &bar, int rpm, int rpm_max, int rpm_shift)
{
    if (rpm_max <= 0) rpm_max = 1;
    int lit = (int)((float)rpm / rpm_max * RpmBar::SEGMENTS + 0.5f);
    if (lit > RpmBar::SEGMENTS) lit = RpmBar::SEGMENTS;

    bool flash = rpm >= rpm_shift;
    bool flash_on = (millis() / 60) % 2;   // ~8 Hz blink at redline

    for (int i = 0; i < RpmBar::SEGMENTS; i++) {
        lv_color_t c;
        if (flash) {
            c = flash_on ? COL_ACCENT : COL_BG;   // blue flash
        } else if (i < lit) {
            c = seg_color(i, RpmBar::SEGMENTS);
        } else {
            c = COL_PANEL_LINE;
        }
        lv_obj_set_style_bg_color(bar.seg[i], c, 0);
    }
}
