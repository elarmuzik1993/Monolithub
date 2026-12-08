#!/usr/bin/env python3
"""Makes res/logo.png (the mark in the window's header) and res/icon.png (the
app's icon) from the Monolit Beatz wordmark.

    python3 tools/make_assets.py <wordmark.png> [res]

The wordmark is images/logo.png in the website's repository. Its red is
#FF0033 and the site shifts it to the palette's #CC0000 with a CSS filter, so
the same shift happens here, once, into the PNGs the app carries.
"""
import sys
from PIL import Image, ImageDraw

RED = (204, 0, 0)
BG = (10, 10, 10)


# the wordmark's first glyph: a red block with the M knocked out of it, twice
# as wide as it is tall (the letter gap after it starts at 3750)
GLYPH = (0, 0, 3750, 1897)


def mark(src_path, w, h, pad_ratio, rounded):
    src = Image.open(src_path).convert("RGBA")
    m = src.crop(GLYPH)

    # the wordmark's #FF0033 becomes the palette's #CC0000 (the site does the
    # same with a CSS filter); the letter itself is the dark background
    px = m.load()
    for y in range(m.height):
        for x in range(m.width):
            r, g, b, a = px[x, y]
            px[x, y] = (RED if a >= 40 and r > 120 and g < 140 else BG) + (255,)

    # the mark as large as the padding allows, keeping its 2:1 shape
    pad = int(min(w, h) * pad_ratio)
    scale = min((w - 2 * pad) / GLYPH[2], (h - 2 * pad) / GLYPH[3])
    m = m.resize((max(1, int(GLYPH[2] * scale)), max(1, int(GLYPH[3] * scale))), Image.LANCZOS)

    out = Image.new("RGBA", (w, h), BG + (255,))
    if rounded:
        mask = Image.new("L", (w * 4, h * 4), 0)
        ImageDraw.Draw(mask).rounded_rectangle((0, 0, w * 4 - 1, h * 4 - 1), radius=min(w, h) * 4 // 6, fill=255)
        out.putalpha(mask.resize((w, h), Image.LANCZOS))
    out.alpha_composite(m, ((w - m.width) // 2, (h - m.height) // 2))
    return out


if __name__ == "__main__":
    src = sys.argv[1]
    dest = (sys.argv[2] if len(sys.argv) > 2 else "res").rstrip("/")
    # the header's mark keeps the glyph's own 2:1 shape, the icon is the square every system wants
    mark(src, 512, 256, 0.06, False).save(dest + "/logo.png")
    mark(src, 512, 512, 0.16, True).save(dest + "/icon.png")
    print("wrote", dest + "/logo.png", dest + "/icon.png")
