#include "display.h"
#include "pins_config.h"
#include <Arduino.h>
#include <Arduino_GFX_Library.h>

// QSPI databus + NV3041A panel
static Arduino_DataBus *bus = new Arduino_ESP32QSPI(
    LCD_CS, LCD_SCK, LCD_SDA0, LCD_SDA1, LCD_SDA2, LCD_SDA3);

static Arduino_GFX *gfx = new Arduino_NV3041A(
    bus, LCD_RST, 1 /* rotation: landscape 480x272 */, true /* IPS */);

// LVGL draw buffers (partial rendering, ~1/8 screen each, double buffered).
static const uint32_t BUF_LINES = 40;
static lv_color_t *buf1 = nullptr;
static lv_color_t *buf2 = nullptr;
static lv_display_t *disp = nullptr;

static void flush_cb(lv_display_t *d, const lv_area_t *area, uint8_t *px_map)
{
    uint32_t w = lv_area_get_width(area);
    uint32_t h = lv_area_get_height(area);

    gfx->draw16bitRGBBitmap(area->x1, area->y1,
                            reinterpret_cast<uint16_t *>(px_map), w, h);
    lv_display_flush_ready(d);
}

static uint32_t tick_cb() { return millis(); }

void display_set_backlight(uint8_t level)
{
    pinMode(LCD_BL, OUTPUT);
    digitalWrite(LCD_BL, level > 0 ? HIGH : LOW);
}

void display_init()
{
    if (!gfx->begin()) {
        Serial.println("[display] gfx->begin() FAILED");
    }
    gfx->fillScreen(BLACK);
    display_set_backlight(255);

    const uint32_t px = TFT_WIDTH * BUF_LINES;
    buf1 = (lv_color_t *)heap_caps_malloc(px * sizeof(lv_color_t),
                                          MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    buf2 = (lv_color_t *)heap_caps_malloc(px * sizeof(lv_color_t),
                                          MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);

    disp = lv_display_create(TFT_WIDTH, TFT_HEIGHT);
    lv_display_set_flush_cb(disp, flush_cb);
    lv_display_set_buffers(disp, buf1, buf2, px * sizeof(lv_color_t),
                           LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_tick_set_cb(tick_cb);
}
