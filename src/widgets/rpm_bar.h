#pragma once
#include <lvgl.h>

// Segmented RPM / shift-light bar drawn as a row of LEDs (green -> yellow ->
// red -> blue flash at redline). Custom widget - not an LVGL default control.
struct RpmBar {
    lv_obj_t *cont = nullptr;
    static const int SEGMENTS = 20;
    lv_obj_t *seg[SEGMENTS] = {nullptr};
};

RpmBar rpm_bar_create(lv_obj_t *parent, lv_coord_t x, lv_coord_t y,
                      lv_coord_t w, lv_coord_t h);
void   rpm_bar_update(RpmBar &bar, int rpm, int rpm_max, int rpm_shift);
