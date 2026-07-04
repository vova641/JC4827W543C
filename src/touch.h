#pragma once
#include <lvgl.h>

// Initializes the GT911 capacitive touch controller and registers it as an
// LVGL pointer input device. Call once from setup(), after display_init().
void touch_init();
