# DashboardOS — AIO Dashboard for JC4827W543C

An open-source race dashboard firmware for the **Guition JC4827W543C**
(ESP32-S3, 4.3" 480×272 IPS, NV3041A QSPI panel, GT911 capacitive touch),
recreating the look of **AIO Dashboard** for SimHub and adapting it from the
original **850×455** design canvas to the board's **480×272** display.

Built with **PlatformIO + Arduino + LVGL 9 + Arduino_GFX**. Custom widgets
(RPM/shift-light bar, gear, gauges) — no default LVGL buttons.

## Status — Stage 1 (foundation)

- [x] PlatformIO project for JC4827W543C (ESP32-S3, QSPI PSRAM)
- [x] NV3041A display bring-up + LVGL 9 (partial-render, double-buffered)
- [x] GT911 touch input driver (no external lib)
- [x] Screen manager with page switching (tap to cycle)
- [x] Main **Race** screen: RPM bar, gear, speed, timing, assists
- [x] **Tyres** screen (placeholder, exercises the manager)
- [x] Telemetry model + demo generator (SimHub link is Stage 3)
- [x] `djson → layout` converter + asset extractor
- [x] Compiles to `firmware.bin`

### Roadmap
- **Stage 2** — pixel-accurate main screen (converted fonts/images, sub-widgets)
- **Stage 3** — SimHub telemetry link (serial / Wi-Fi)
- **Stage 4** — remaining pages (Standings, Relative, Fuel, Electronics, Damage…)

## Build & flash

```bash
pip install platformio
pio run                 # build -> .pio/build/jc4827w543c/firmware.bin
pio run -t upload       # flash the board over USB
pio device monitor      # 115200 baud
```

> Pin map lives in [`src/pins_config.h`](src/pins_config.h). If the panel stays
> black or touch is offset, verify the pins against your specific board revision.

## Layout / asset pipeline

The original AIO Dashboard SimHub package (`.simhubdash`) is a ZIP of `.djson`
screen descriptions plus fonts and images. Two tools turn it into project data:

```bash
# extract fonts (.ttf) and images (.png/.jpg) from an unzipped package
python3 tools/extract_assets.py "<unzipped .simhubdash dir>" --out assets

# flatten a .djson screen into scaled layout JSON (850x455 -> 480x272)
python3 tools/djson_convert.py data/main_dash.djson -o data/main_dash.layout.json
```

The layout JSON (positions, sizes, colors, fonts, text, telemetry bindings)
drives Stage 2 codegen toward a 1:1 copy.

## Project structure

```
src/
  main.cpp            boot, LVGL loop, navigation
  display.{h,cpp}     NV3041A QSPI + LVGL flush
  touch.{h,cpp}       GT911 driver -> LVGL pointer
  telemetry.{h,cpp}   SimHub data model + demo generator
  pins_config.h       board pin map
  ui/                 theme, screen manager
  pages/              race, tyres, …
  widgets/            rpm_bar, … (custom, reusable)
tools/                djson converter, asset extractor
assets/               extracted fonts & images
data/                 sample .djson + generated layout JSON
```

## Credits
Original dashboard design: **AIO Dashboard** by TheKingM249
(<https://github.com/thekingm249/AIO-DASHBOARD>). This firmware is an
independent adaptation for the JC4827W543C hardware.
