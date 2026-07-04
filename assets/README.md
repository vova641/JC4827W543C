# Assets

Extracted from the **AIO Dashboard** SimHub package with
[`tools/extract_assets.py`](../tools/extract_assets.py).

- `images/` — PNG/JPG icons, flags, and graphics used by the dashboard screens.
- `fonts/` — the TTF font families referenced by the `.djson` screens
  (CPMono, Dubai, EagleSans, EurasiaEx, Eurostar, Roboto, Scania Sans).

The original package bundles ~129 fonts; only the families actually referenced
by the dashboard are committed here. To regenerate the full set from a package:

```bash
python3 tools/extract_assets.py "<unzipped .simhubdash dir>" --out assets
```

Fonts and images are property of their respective authors and are included for
faithful reproduction of the original dashboard design.
