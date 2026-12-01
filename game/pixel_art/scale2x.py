#!/usr/bin/env python3
"""Scale every image under SRC by 2x, writing results to DEST with the same folder layout."""

import argparse
import sys
from pathlib import Path

from PIL import Image, UnidentifiedImageError

IMAGE_EXTS = {".png", ".jpg", ".jpeg", ".bmp",
              ".gif", ".tga", ".tif", ".tiff", ".webp"}

FILTERS = {
    "nearest": Image.Resampling.NEAREST,    # sharp edges, best for pixel art
    "bilinear": Image.Resampling.BILINEAR,
    "bicubic": Image.Resampling.BICUBIC,
    "lanczos": Image.Resampling.LANCZOS,    # smoothest, best for photos
}


def scale_image(src_path, dst_path, resample):
    with Image.open(src_path) as im:
        base = im
        # Palette images with transparency or smooth filters need full colour
        if im.mode == "P" and ("transparency" in im.info or resample != Image.Resampling.NEAREST):
            base = im.convert("RGBA")
        out = base.resize((im.width * 2, im.height * 2), resample)

    # JPEG can't store alpha, so drop it
    if dst_path.suffix.lower() in {".jpg", ".jpeg"} and out.mode not in ("RGB", "L"):
        out = out.convert("RGB")

    dst_path.parent.mkdir(parents=True, exist_ok=True)
    out.save(dst_path)


def main():
    parser = argparse.ArgumentParser(
        description="Scale images 2x, recursively.")
    parser.add_argument("src", type=Path, nargs="?", default=Path("."),
                        help="source folder (default: current folder)")
    parser.add_argument("--dest", type=Path, required=True,
                        help="output folder")
    parser.add_argument("--filter", choices=FILTERS, default="nearest",
                        help="resampling filter (default: nearest)")
    args = parser.parse_args()

    src = args.src.resolve()
    dest = args.dest.resolve()
    if not src.is_dir():
        sys.exit(f"error: {src} is not a directory")
    if src == dest:
        sys.exit("error: --dest must be different from the source folder")

    resample = FILTERS[args.filter]
    scaled = failed = 0

    for path in sorted(src.rglob("*")):
        if not path.is_file() or path.suffix.lower() not in IMAGE_EXTS:
            continue
        if dest in path.parents:  # skip the output tree if it lives inside src
            continue

        rel = path.relative_to(src)
        target = dest / rel
        try:
            scale_image(path, target, resample)
            scaled += 1
            print(f"{rel} -> {target}")
        except (OSError, ValueError, UnidentifiedImageError) as e:
            failed += 1
            print(f"skipped {rel}: {e}", file=sys.stderr)

    print(f"done: {scaled} scaled, {failed} failed")


if __name__ == "__main__":
    main()
