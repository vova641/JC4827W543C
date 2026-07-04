#pragma once
#include <lvgl.h>

// Brings up the NV3041A panel over QSPI and wires it to LVGL as the active
// display. Call once from setup(), after lv_init().
void display_init();

// Set backlight (0..255). Currently on/off (>0 = on) unless PWM is wired.
void display_set_backlight(uint8_t level);
