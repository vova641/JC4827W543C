#include "telemetry.h"
#include <math.h>
#include <stdio.h>

Telemetry g_tel;

// Simple demo: sweeps RPM/speed/gear so the UI is visibly alive before the
// SimHub link is implemented.
void telemetry_demo_update(uint32_t now_ms)
{
    float t = now_ms / 1000.0f;
    float phase = fmodf(t, 6.0f) / 6.0f;         // 0..1 ramp every 6s

    g_tel.rpm_max = 8500;
    g_tel.rpm_shift = 7800;
    g_tel.rpm = (int)(1200 + phase * (g_tel.rpm_max - 1200));
    g_tel.speed = (int)(phase * 285);
    g_tel.gear = 1 + (int)(phase * 6);           // 1..7
    g_tel.throttle = phase;
    g_tel.brake = phase < 0.1f ? (0.1f - phase) * 10.0f : 0.0f;

    g_tel.position = 3;
    g_tel.positions_total = 20;
    g_tel.lap = 5;
    g_tel.laps_total = 18;
    g_tel.fuel = 42.5f;
    g_tel.water_temp = 92;
    g_tel.oil_temp = 105;
    g_tel.brake_bias = 56;
    g_tel.tc = 3;
    g_tel.abs = 2;
    g_tel.drs = phase > 0.6f;
    g_tel.pit_limiter = false;

    for (int i = 0; i < 4; i++) {
        g_tel.tyre_temp[i] = 78 + i * 3;
        g_tel.tyre_press[i] = 27.5f + i * 0.2f;
    }

    snprintf(g_tel.last_lap, sizeof(g_tel.last_lap), "1:32.415");
    snprintf(g_tel.best_lap, sizeof(g_tel.best_lap), "1:31.980");
    snprintf(g_tel.delta, sizeof(g_tel.delta), "+0.435");
}
