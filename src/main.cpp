#include <Arduino.h>
#include <lvgl.h>

#include "display.h"
#include "touch.h"
#include "telemetry.h"
#include "ui/screen_manager.h"
#include "pages/race_screen.h"
#include "pages/tyres_screen.h"

// Tap anywhere to cycle to the next screen (temporary navigation).
static void on_screen_click(lv_event_t *e)
{
    (void)e;
    ScreenManager::next();
}

static void install_nav()
{
    // Attach the click handler to whichever screen becomes active.
    lv_obj_t *scr = lv_screen_active();
    if (scr) lv_obj_add_event_cb(scr, on_screen_click, LV_EVENT_CLICKED, nullptr);
}

void setup()
{
    Serial.begin(115200);
    delay(200);
    Serial.println("\n[DashboardOS] boot");

    lv_init();
    display_init();
    touch_init();

    ScreenManager::init();
    int race = ScreenManager::add("Race", race_screen_build, race_screen_update);
    ScreenManager::add("Tyres", tyres_screen_build, tyres_screen_update);
    ScreenManager::show(race);
    install_nav();

    Serial.println("[DashboardOS] UI ready");
}

void loop()
{
    uint32_t now = millis();
    telemetry_demo_update(now);
    ScreenManager::tick();
    lv_timer_handler();
    delay(5);
}
