"""PvZ 1.5 (v4.36): the Forest's art, from Bubba's own pictures.

Usage (from the repo root):  python tools/pvz15/gen_forest.py && python tools/pvz15/gen_modart.py

- forest.webp (the forest lawn, laid out like the game's 1400x600 lawns) -> src/Lawn/ForestImage.h
- forest_bush_original.webp -> mod-art/forest_bush.png (the lawn around it cut away)
- forest_bush_charred_original.webp -> mod-art/forest_bush_charred.png (the same, and the brick in the corner)
- beeshooter_original.webp -> mod-art/beeshooter.png
- the bees (drawn here): mod-art/forest_bee_0..4.png, 0 plain, 1 glowing yellow, 2-4 with 1-3 pollen dots
To swap a picture, change its original (or the PNG in mod-art) and run both scripts again.
"""
import io
import os
import numpy as np
from PIL import Image, ImageDraw, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
ART = os.path.join(ROOT, "mod-art")


def original(name):
    return Image.open(os.path.join(HERE, name)).convert("RGBA")


def fit(im, width=None, height=None):
    im = im.crop(im.getbbox())
    scale = width / im.width if width else height / im.height
    pre = im.convert("RGBa").resize((round(im.width * scale), round(im.height * scale)), Image.LANCZOS)
    return pre.convert("RGBA")


def lawn():
    im = original("forest.webp").convert("RGB").resize((1400, 600), Image.LANCZOS)
    buf = io.BytesIO()
    im.save(buf, "JPEG", quality=90)
    data = buf.getvalue()
    with open(os.path.join(ROOT, "src", "Lawn", "ForestImage.h"), "w", newline="\n") as f:
        f.write("// PvZ 1.5 (v4.36): Bubba's forest lawn (JPEG), written to userdata and loaded at runtime\n")
        f.write("// Made by tools/pvz15/gen_forest.py\n#pragma once\n#include <cstddef>\n")
        f.write("static const unsigned char kForestJpg[] = {\n")
        for i in range(0, len(data), 24):
            f.write(",".join(str(b) for b in data[i:i + 24]) + ",\n")
        f.write("};\nstatic const size_t kForestJpgSize = sizeof(kForestJpg);\n")


def bush():
    # the lawn is teal (blue), the bush is dark green: fill the teal in from the edges
    im = original("forest_bush_original.webp")
    a = np.asarray(im).astype(int)
    teal = (a[..., 2] > 72) & (a[..., 1] > 100) & (a[..., 2] * 100 > a[..., 1] * 52)
    mask = Image.fromarray(np.where(teal, 255, 0).astype(np.uint8)).convert("L")
    pad = Image.new("L", (im.width + 2, im.height + 2), 255)
    pad.paste(mask, (1, 1))
    ImageDraw.floodfill(pad, (0, 0), 128)
    keep = Image.fromarray(np.where(np.asarray(pad)[1:-1, 1:-1] == 128, 0, 255).astype(np.uint8)).copy()
    # drop loose lawn specks: keep only the piece in the middle
    ImageDraw.floodfill(keep, (im.width // 2, im.height // 2), 200)
    keep = keep.point(lambda v: 255 if v == 200 else 0)
    keep = keep.filter(ImageFilter.MinFilter(3)).filter(ImageFilter.GaussianBlur(1))
    im.putalpha(keep)
    fit(im, width=104).save(os.path.join(ART, "forest_bush.png"))


def charred():
    im = original("forest_bush_charred_original.webp")
    a = np.asarray(im).astype(int)
    lum = a[..., :3].max(axis=2)
    alpha = np.clip((105 - lum) * 255 // 75, 0, 255)
    alpha[:20, 88:] = 0     # the brick
    alpha[90:, 88:] = 0     # specks of lawn
    out = np.zeros(a.shape, np.uint8)
    out[..., :3] = (18, 14, 12)
    out[..., 3] = alpha
    fit(Image.fromarray(out, "RGBA"), width=96).save(os.path.join(ART, "forest_bush_charred.png"))


def bees():
    # round, dark and yellow stripes, a big eye, small wings; once pollinated it glows
    # yellow and glowing balls of pollen (the dots) fly along with it
    s = 8
    w, h = 64, 48
    dark = (45, 28, 18, 255)
    for k in range(5):
        glow = Image.new("RGBA", (w * s, h * s), (255, 235, 70, 0))
        if k:
            d = ImageDraw.Draw(glow)
            d.ellipse((9 * s, 7 * s, 52 * s, 43 * s), fill=(255, 235, 70, 215))
            glow = glow.filter(ImageFilter.GaussianBlur(2.6 * s))
        im = Image.new("RGBA", (w * s, h * s), (45, 28, 18, 0))
        d = ImageDraw.Draw(im)

        def px(*v):
            return tuple(int(x * s) for x in v)
        d.polygon([px(8, 26), px(17, 22), px(17, 30)], fill=dark)                       # stinger, at the back
        for x in (22, 28, 34, 40):
            d.line([px(x, 34), px(x - 1.5, 39)], fill=dark, width=int(1.4 * s))         # legs
        d.line([px(41, 17), px(45, 11)], fill=dark, width=int(1.4 * s))                 # feelers
        d.line([px(44, 18), px(49, 13)], fill=dark, width=int(1.4 * s))
        d.ellipse(px(14, 14, 48, 37), fill=(250, 196, 50, 255) if k == 0 else (255, 224, 40, 255))
        mask = Image.new("L", im.size, 0)
        ImageDraw.Draw(mask).ellipse(px(14, 14, 48, 37), fill=255)
        stripes = Image.new("L", im.size, 0)
        sd = ImageDraw.Draw(stripes)
        for x in (19, 26, 33):
            sd.line([px(x, 12), px(x + 2, 40)], fill=255, width=int(3.6 * s))
        im.paste(dark, mask=Image.composite(stripes, Image.new("L", im.size, 0), mask))
        d.ellipse(px(14, 14, 48, 37), outline=dark, width=int(1.8 * s))
        d.ellipse(px(39, 21, 45.5, 29.5), fill=(255, 255, 255, 255), outline=dark, width=int(1 * s))
        d.ellipse(px(41.5, 23, 45, 28), fill=dark)
        d.ellipse(px(23, 6, 33, 19), fill=(205, 225, 235, 235), outline=dark, width=int(1.2 * s))   # wings
        d.ellipse(px(16, 8, 28, 20), fill=(245, 250, 255, 245), outline=dark, width=int(1.2 * s))
        im = Image.alpha_composite(glow, im)
        for x, y in [(56, 25), (39, 42), (10, 12)][:max(k - 1, 0)]:                      # pollen
            ball = Image.new("RGBA", im.size, (255, 235, 90, 0))
            ImageDraw.Draw(ball).ellipse(px(x - 6, y - 6, x + 6, y + 6), fill=(255, 235, 90, 200))
            im = Image.alpha_composite(im, ball.filter(ImageFilter.GaussianBlur(1.3 * s)))
            d = ImageDraw.Draw(im)
            d.ellipse(px(x - 4, y - 4, x + 4, y + 4), fill=(255, 190, 40, 255))
            d.ellipse(px(x - 2.8, y - 2.8, x + 2.4, y + 2.4), fill=(255, 250, 200, 255))
        im.convert("RGBa").resize((w, h), Image.LANCZOS).convert("RGBA").save(os.path.join(ART, "forest_bee_%d.png" % k))


lawn()
bush()
charred()
fit(original("beeshooter_original.webp"), height=84).save(os.path.join(ART, "beeshooter.png"))
bees()
