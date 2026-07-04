#!/usr/bin/env python3
"""
extract_assets.py  -  Pull fonts and images out of a .simhubdash package.

A .simhubdash file is a ZIP. Inside, every "*.djson.ressources" file is itself
a ZIP holding the images (PNG/JPG) referenced by that screen, and the
"_SHFonts" folder holds the TTF fonts.

This extracts:
  - all unique images   -> assets/images/
  - all unique fonts    -> assets/fonts/

Usage:
    python3 tools/extract_assets.py PACKAGE_DIR [--out assets]

PACKAGE_DIR is the already-unzipped .simhubdash folder (the one that contains
the *.djson files and the _SHFonts directory).
"""
import argparse
import glob
import hashlib
import os
import shutil
import zipfile


def file_md5(path):
    h = hashlib.md5()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(65536), b""):
            h.update(chunk)
    return h.hexdigest()


def extract_images(pkg_dir, out_dir):
    os.makedirs(out_dir, exist_ok=True)
    seen = {}  # md5 -> filename
    count = 0
    for res in glob.glob(os.path.join(pkg_dir, "*.ressources")):
        try:
            z = zipfile.ZipFile(res)
        except zipfile.BadZipFile:
            continue
        for name in z.namelist():
            ext = os.path.splitext(name)[1].lower()
            if ext not in (".png", ".jpg", ".jpeg"):
                continue
            data = z.read(name)
            md5 = hashlib.md5(data).hexdigest()
            if md5 in seen:
                continue
            base = os.path.basename(name)
            target = os.path.join(out_dir, base)
            # avoid name collisions between different images
            if os.path.exists(target) and file_md5(target) != md5:
                stem, e = os.path.splitext(base)
                target = os.path.join(out_dir, f"{stem}_{md5[:6]}{e}")
            with open(target, "wb") as f:
                f.write(data)
            seen[md5] = os.path.basename(target)
            count += 1
    return count


def extract_fonts(pkg_dir, out_dir):
    os.makedirs(out_dir, exist_ok=True)
    src = os.path.join(pkg_dir, "_SHFonts")
    count = 0
    if not os.path.isdir(src):
        return 0
    for name in os.listdir(src):
        if name.lower().endswith((".ttf", ".otf")):
            shutil.copy2(os.path.join(src, name), os.path.join(out_dir, name))
            count += 1
    return count


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("pkg_dir")
    ap.add_argument("--out", default="assets")
    args = ap.parse_args()

    imgs = extract_images(args.pkg_dir, os.path.join(args.out, "images"))
    fonts = extract_fonts(args.pkg_dir, os.path.join(args.out, "fonts"))
    print(f"Extracted {imgs} unique images -> {args.out}/images")
    print(f"Extracted {fonts} fonts        -> {args.out}/fonts")


if __name__ == "__main__":
    main()
