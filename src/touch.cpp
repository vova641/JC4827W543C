#include "touch.h"
#include "pins_config.h"
#include <Arduino.h>
#include <Wire.h>

// Minimal GT911 driver (no external lib): reads a single touch point and
// feeds it to LVGL. Landscape orientation matches display rotation = 1.

static const uint16_t GT911_POINT_INFO = 0x814E;
static const uint16_t GT911_POINT_1 = 0x8150;

static uint8_t gt911_addr = TOUCH_ADDR;

static bool gt911_write_reg(uint16_t reg, uint8_t val)
{
    Wire.beginTransmission(gt911_addr);
    Wire.write(reg >> 8);
    Wire.write(reg & 0xFF);
    Wire.write(val);
    return Wire.endTransmission() == 0;
}

static bool gt911_read(uint16_t reg, uint8_t *buf, size_t len)
{
    Wire.beginTransmission(gt911_addr);
    Wire.write(reg >> 8);
    Wire.write(reg & 0xFF);
    if (Wire.endTransmission(false) != 0) return false;
    size_t got = Wire.requestFrom((int)gt911_addr, (int)len);
    for (size_t i = 0; i < len && Wire.available(); i++) buf[i] = Wire.read();
    return got == len;
}

static void gt911_reset()
{
    pinMode(TOUCH_RST, OUTPUT);
    pinMode(TOUCH_INT, OUTPUT);
    digitalWrite(TOUCH_RST, LOW);
    digitalWrite(TOUCH_INT, LOW);   // select I2C addr 0x5D
    delay(10);
    digitalWrite(TOUCH_RST, HIGH);
    delay(10);
    pinMode(TOUCH_INT, INPUT);
    delay(50);
}

static void touch_read_cb(lv_indev_t *indev, lv_indev_data_t *data)
{
    uint8_t status = 0;
    if (!gt911_read(GT911_POINT_INFO, &status, 1)) {
        data->state = LV_INDEV_STATE_RELEASED;
        return;
    }
    uint8_t points = status & 0x0F;
    bool ready = status & 0x80;

    if (ready && points > 0) {
        uint8_t p[4];
        if (gt911_read(GT911_POINT_1, p, 4)) {
            uint16_t x = p[0] | (p[1] << 8);
            uint16_t y = p[2] | (p[3] << 8);
            data->point.x = x;
            data->point.y = y;
            data->state = LV_INDEV_STATE_PRESSED;
        } else {
            data->state = LV_INDEV_STATE_RELEASED;
        }
    } else {
        data->state = LV_INDEV_STATE_RELEASED;
    }

    if (ready) gt911_write_reg(GT911_POINT_INFO, 0);  // clear status
}

void touch_init()
{
    Wire.begin(TOUCH_SDA, TOUCH_SCL);
    Wire.setClock(400000);
    gt911_reset();

    lv_indev_t *indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, touch_read_cb);
}
