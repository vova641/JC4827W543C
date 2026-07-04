#pragma once
#include <lvgl.h>

// Placeholder Tyres screen (four-corner temps/pressures). Full fidelity in a
// later stage; included now to exercise the screen manager.
void tyres_screen_build(lv_obj_t *root);
void tyres_screen_update();
