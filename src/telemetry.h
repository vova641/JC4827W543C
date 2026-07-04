#pragma once
#include <stdint.h>

// Telemetry snapshot fed to the UI. This mirrors the subset of SimHub game
// data the AIO Dashboard screens consume. Stage 3 fills it from the SimHub
// serial/wifi link; for now it is driven by a demo generator.
struct Telemetry {
    // Powertrain
    int   gear = 0;          // -1 = R, 0 = N, 1..n
    int   speed = 0;         // km/h
    int   rpm = 0;
    int   rpm_max = 8000;
    int   rpm_shift = 7200;  // shift-light threshold
    float throttle = 0;      // 0..1
    float brake = 0;         // 0..1
    float clutch = 0;        // 0..1

    // Fuel / engine
    float fuel = 0;          // liters
    float fuel_per_lap = 0;
    int   water_temp = 0;    // C
    int   oil_temp = 0;      // C

    // Session / timing
    int   position = 1;
    int   positions_total = 20;
    int   lap = 1;
    int   laps_total = 0;
    char  last_lap[16] = "--:--.---";
    char  best_lap[16] = "--:--.---";
    char  delta[16] = "+0.000";

    // Tyres (FL, FR, RL, RR)
    int   tyre_temp[4] = {0, 0, 0, 0};
    float tyre_press[4] = {0, 0, 0, 0};

    // Assists / flags
    int   tc = 0;
    int   abs = 0;
    int   brake_bias = 0;    // %
    bool  drs = false;
    bool  pit_limiter = false;
    bool  flag_blue = false;
    bool  flag_yellow = false;
};

// Global live telemetry instance.
extern Telemetry g_tel;

// Advance the built-in demo generator (used until SimHub link exists).
void telemetry_demo_update(uint32_t now_ms);
