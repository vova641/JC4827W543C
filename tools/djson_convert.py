#!/usr/bin/env python3
"""
djson_convert.py  -  SimHub .djson  ->  normalized layout JSON

Reads a SimHub dashboard/widget .djson file and flattens it into a list of
UI elements with absolute coordinates, colors, fonts, text and telemetry
bindings. Optionally scales the layout from the source design canvas to the
target display resolution (default 850x455 -> 480x272).

This is the first stage of the "SimHub djson -> LVGL" pipeline. Stage 2
(codegen) consumes the JSON produced here.

Usage:
    python3 tools/djson_convert.py INPUT.djson [-o OUT.json]
            [--target-w 480 --target-h 272] [--screen N]
"""
import argparse
import json
import os
import sys

CHILD_KEYS = ("Items", "Childrens", "Children")


def short_type(obj):
    t = obj.get("$type", "")
    return t.split(",")[0].split(".")[-1]


def argb_to_rgba(hexstr):
    """SimHub stores colors as #AARRGGBB. Return (r,g,b,a) ints, or None."""
    if not hexstr or not isinstance(hexstr, str) or not hexstr.startswith("#"):
        return None
    h = hexstr[1:]
    if len(h) == 8:
        a = int(h[0:2], 16)
        r = int(h[2:4], 16)
        g = int(h[4:6], 16)
        b = int(h[6:8], 16)
        return (r, g, b, a)
    if len(h) == 6:
        r = int(h[0:2], 16)
        g = int(h[2:4], 16)
        b = int(h[4:6], 16)
        return (r, g, b, 255)
    return None


def binding_expr(obj, prop):
    """Extract the telemetry formula bound to a property, if any."""
    b = obj.get("Bindings")
    if not isinstance(b, dict):
        return None
    entry = b.get(prop)
    if isinstance(entry, dict):
        f = entry.get("Formula")
        if isinstance(f, dict):
            e = f.get("Expression")
            if e:
                return e
    return None


def collect_bindings(obj):
    b = obj.get("Bindings")
    out = {}
    if isinstance(b, dict):
        for prop, entry in b.items():
            if isinstance(entry, dict):
                f = entry.get("Formula")
                if isinstance(f, dict) and f.get("Expression"):
                    out[prop] = f["Expression"]
    return out


def flatten(obj, ox, oy, out, depth=0):
    """Recursively flatten items, accumulating parent offsets for layers."""
    t = short_type(obj)

    left = float(obj.get("Left", 0) or 0)
    top = float(obj.get("Top", 0) or 0)
    ax = ox + left
    ay = oy + top

    if t == "Layer":
        # Layers are logical containers; children carry their own Left/Top
        # relative to the screen (SimHub layers do not offset children),
        # so we do not add ax/ay to the offset.
        for key in CHILD_KEYS:
            for c in obj.get(key, []) or []:
                flatten(c, ox, oy, out, depth + 1)
        return

    el = {
        "type": t,
        "name": obj.get("Name"),
        "x": round(ax, 2),
        "y": round(ay, 2),
        "w": round(float(obj.get("Width", 0) or 0), 2),
        "h": round(float(obj.get("Height", 0) or 0), 2),
        "visible": obj.get("Visible", True),
        "depth": depth,
    }

    bg = argb_to_rgba(obj.get("BackgroundColor"))
    if bg:
        el["bg"] = bg

    if t == "TextItem":
        el["text"] = obj.get("Text", "")
        el["font"] = obj.get("Font")
        el["font_size"] = obj.get("FontSize")
        el["font_weight"] = obj.get("FontWeight")
        el["color"] = argb_to_rgba(obj.get("TextColor"))
        el["h_align"] = obj.get("HorizontalAlignment")
        el["v_align"] = obj.get("VerticalAlignment")
    elif t == "RectangleItem":
        bs = obj.get("BorderStyle") or {}
        el["radius"] = bs.get("RadiusTopLeft", 0)
    elif t == "ImageItem":
        img = obj.get("Image")
        el["image"] = img.get("Name") if isinstance(img, dict) else img
    elif t == "LinearGaugeItem":
        el["min"] = obj.get("Minimum")
        el["max"] = obj.get("Maximum")
        el["gauge_color"] = argb_to_rgba(obj.get("GaugeColor"))
        el["orientation"] = obj.get("GaugeOrientation")
        el["alignment"] = obj.get("GaugeAlignment")
    elif t == "WidgetItem":
        el["widget_file"] = obj.get("FileName")

    binds = collect_bindings(obj)
    if binds:
        el["bindings"] = binds

    out.append(el)

    for key in CHILD_KEYS:
        for c in obj.get(key, []) or []:
            flatten(c, ax, ay, out, depth + 1)


def scale_elements(elements, sx, sy):
    for el in elements:
        el["x"] = round(el["x"] * sx, 2)
        el["y"] = round(el["y"] * sy, 2)
        el["w"] = round(el["w"] * sx, 2)
        el["h"] = round(el["h"] * sy, 2)
        if el.get("font_size"):
            el["font_size"] = round(float(el["font_size"]) * sy, 2)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("input")
    ap.add_argument("-o", "--output")
    ap.add_argument("--target-w", type=int, default=480)
    ap.add_argument("--target-h", type=int, default=272)
    ap.add_argument("--screen", type=int, default=None,
                    help="Only export this screen index")
    ap.add_argument("--no-scale", action="store_true")
    args = ap.parse_args()

    with open(args.input, encoding="utf-8") as f:
        d = json.load(f)

    base_w = float(d.get("BaseWidth", 850))
    base_h = float(d.get("BaseHeight", 455))
    screens = d.get("Screens", [])

    sx = args.target_w / base_w
    sy = args.target_h / base_h

    result = {
        "source": os.path.basename(args.input),
        "base_w": base_w,
        "base_h": base_h,
        "target_w": args.target_w,
        "target_h": args.target_h,
        "scale_x": round(sx, 5),
        "scale_y": round(sy, 5),
        "scaled": not args.no_scale,
        "screens": [],
    }

    for i, s in enumerate(screens):
        if args.screen is not None and i != args.screen:
            continue
        elements = []
        for it in s.get("Items", []) or []:
            flatten(it, 0, 0, elements)
        if not args.no_scale:
            scale_elements(elements, sx, sy)
        result["screens"].append({
            "index": i,
            "name": s.get("Name"),
            "in_game": s.get("InGameScreen"),
            "idle": s.get("IdleScreen"),
            "element_count": len(elements),
            "elements": elements,
        })

    out = args.output or (os.path.splitext(args.input)[0] + ".layout.json")
    with open(out, "w", encoding="utf-8") as f:
        json.dump(result, f, indent=2, ensure_ascii=False)

    print(f"Wrote {out}")
    for s in result["screens"]:
        print(f"  screen {s['index']}: {s['element_count']} elements "
              f"(in_game={s['in_game']})")


if __name__ == "__main__":
    main()
