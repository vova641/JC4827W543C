#pragma once
#include <lvgl.h>

// AIO-Dashboard-inspired palette (screens are predominantly black with
// high-contrast telemetry). Values approximate the original .djson colors.
#define COL_BG          lv_color_hex(0x000000)
#define COL_PANEL       lv_color_hex(0x0A0A0A)
#define COL_PANEL_LINE  lv_color_hex(0x1E1E1E)
#define COL_TEXT        lv_color_hex(0xFFFFFF)
#define COL_TEXT_DIM    lv_color_hex(0x9A9A9A)
#define COL_ACCENT      lv_color_hex(0x00B7FF)
#define COL_GREEN       lv_color_hex(0x2ECC40)
#define COL_YELLOW      lv_color_hex(0xFFDC00)
#define COL_RED         lv_color_hex(0xFF3B30)
#define COL_PURPLE      lv_color_hex(0xB10DC9)
#define COL_ORANGE      lv_color_hex(0xFF8C00)

// Font aliases. Stage 2 replaces these with converted Eurostile/CPMono TTFs;
// for now we map to bundled Montserrat sizes closest to the original.
#define FONT_HUGE    (&lv_font_montserrat_48)   // gear
#define FONT_XL      (&lv_font_montserrat_40)   // speed
#define FONT_L       (&lv_font_montserrat_28)
#define FONT_M       (&lv_font_montserrat_20)
#define FONT_S       (&lv_font_montserrat_14)
