#pragma once
// -----------------------------------------------------------------------------
// Guition JC4827W543C pin map
// 4.3" 480x272 IPS, NV3041A controller over QSPI, GT911 capacitive touch.
//
// NOTE: These pins match the common Guition JC4827W543 board revision. If your
// panel stays black or touch is offset, verify against your unit's schematic
// and adjust here only.
// -----------------------------------------------------------------------------

// Display resolution (physical panel)
#define TFT_WIDTH   480
#define TFT_HEIGHT  272

// --- Display: QSPI bus ---
#define LCD_CS    45
#define LCD_SCK   47
#define LCD_SDA0  21
#define LCD_SDA1  48
#define LCD_SDA2  40
#define LCD_SDA3  39
#define LCD_RST   -1   // reset handled internally / not wired
#define LCD_BL     1   // backlight enable

// --- Touch: GT911 over I2C ---
#define TOUCH_SDA  8
#define TOUCH_SCL  4
#define TOUCH_INT  3
#define TOUCH_RST  38
#define TOUCH_ADDR 0x5D  // GT911 default (0x14 on some units)
