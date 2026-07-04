#pragma once
#include <lvgl.h>

// Main race screen: RPM bar, central gear + speed, side info panels, timing
// row and assist indicators. Layout is adapted from the AIO Dashboard main
// screen (design canvas 850x455) to the 480x272 panel.
void race_screen_build(lv_obj_t *root);
void race_screen_update();
