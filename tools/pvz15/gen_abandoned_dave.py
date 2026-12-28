"""PvZ 1.5 (v5.10): the Abandoned Dave world's vines and algae, drawn here (no pictures from Bubba yet)
-> mod-art/dave_vine_0..2.png, mod-art/dave_algae.png

Usage (from the repo root):  python tools/pvz15/gen_abandoned_dave.py && python tools/pvz15/gen_modart.py
"""
import math
import os
import random
from PIL import Image, ImageDraw, ImageFilter

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
K = 4   # drawn this much bigger, then shrunk
OUTLINE = (22, 42, 14, 255)


def save(im, name, size):
    im.convert("RGBa").resize(size, Image.LANCZOS).convert("RGBA").save(os.path.join(ROOT, "mod-art", name + ".png"))


def leaf(d, x, y, angle, size, color):
    tip = (x + math.cos(angle) * size, y + math.sin(angle) * size)
    side = angle + math.pi / 2
    w = size * .36
    mid = (x + math.cos(angle) * size * .42, y + math.sin(angle) * size * .42)
    a = (mid[0] + math.cos(side) * w, mid[1] + math.sin(side) * w)
    b = (mid[0] - math.cos(side) * w, mid[1] - math.sin(side) * w)
    d.polygon([(x, y), a, tip, b], fill=color, outline=OUTLINE, width=K)
    d.line([(x, y), tip], fill=(24, 70, 20, 255), width=K // 2 + 1)


def stem(rng, d, points, width, color, light):
    n = len(points)
    size = [width * (1 - .72 * i / n) for i in range(n)]
    for (x, y), r in zip(points, size):
        d.ellipse([x - r - K, y - r - K, x + r + K, y + r + K], fill=OUTLINE)
    for i in range(6, n - 4, 11):   # thorns
        (x0, y0), (x1, y1) = points[i], points[i + 1]
        a = math.atan2(y1 - y0, x1 - x0) + (math.pi / 2 if (i // 11) % 2 else -math.pi / 2)
        r = size[i]
        tip = (x0 + math.cos(a) * (r + 5 * K), y0 + math.sin(a) * (r + 5 * K))
        b = (math.cos(a + math.pi / 2) * 2.2 * K, math.sin(a + math.pi / 2) * 2.2 * K)
        d.polygon([(x0 + b[0], y0 + b[1]), tip, (x0 - b[0], y0 - b[1])], fill=(190, 176, 120, 255), outline=OUTLINE, width=K // 2)
    for (x, y), r in zip(points, size):
        d.ellipse([x - r, y - r, x + r, y + r], fill=color)
    for (x, y), r in zip(points, size):
        d.ellipse([x - r * .55, y - r * .7, x + r * .15, y - r * .05], fill=light)
    for i in range(4, n - 2, 9):
        x, y = points[i]
        leaf(d, x, y, rng.uniform(-math.pi, 0) if i % 2 else rng.uniform(-math.pi * .9, math.pi * .1), rng.uniform(9, 14) * K,
             rng.choice([(66, 138, 40, 255), (92, 160, 48, 255), (120, 150, 52, 255), (52, 112, 44, 255)]))


def vine(seed):
    rng = random.Random(seed)
    w, h = 104, 104
    im = Image.new("RGBA", (w * K, h * K), (0, 0, 0, 0))
    shadow = Image.new("RGBA", im.size, (0, 0, 0, 0))
    ImageDraw.Draw(shadow).ellipse([8 * K, 72 * K, 96 * K, 100 * K], fill=(0, 0, 0, 90))
    im.alpha_composite(shadow.filter(ImageFilter.GaussianBlur(3 * K)))
    d = ImageDraw.Draw(im)
    # stems that crawl over the ground from side to side, then ones that curl up
    for s in range(3):
        y0 = (62 + s * 12) * K
        flip = rng.random() < .5
        amp, turn = rng.uniform(5, 10) * K, rng.uniform(1.6, 2.5)
        pts = []
        for i in range(70):
            t = i / 69
            x = (10 + 84 * t) * K
            pts.append((w * K - x if flip else x, y0 + math.sin(t * math.pi * turn + s) * amp))
        stem(rng, d, pts, rng.uniform(5.5, 7) * K, (58, 104, 34, 255), (112, 158, 62, 255))
    for s in range(3):
        x0 = (26 + s * 26 + rng.uniform(-6, 6)) * K
        way = -1 if (s + seed) % 2 else 1
        top = rng.uniform(46, 66) * K
        pts = []
        for i in range(60):
            t = i / 59
            curl = max(0, t - .62) / .38
            x = x0 + way * (math.sin(t * math.pi * 1.5) * 9 * K - curl * 14 * K * math.sin(curl * math.pi * 1.2))
            y = (92 * K) - top * (t if t < .72 else .72 + math.sin((t - .72) / .28 * math.pi * 1.2) * .16)
            pts.append((x, y))
        stem(rng, d, pts, rng.uniform(5, 6.4) * K, (74, 124, 40, 255), (136, 182, 72, 255))
    save(im, f"dave_vine_{seed}", (w, h))


def algae():
    rng = random.Random(8)
    w, h = 88, 60
    im = Image.new("RGBA", (w * K, h * K), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    blobs = [(w / 2 + math.cos(a) * rng.uniform(17, 27), h / 2 + math.sin(a) * rng.uniform(9, 14), rng.uniform(10, 15)) for a in [i * math.pi / 7 for i in range(14)]]
    blobs.append((w / 2, h / 2, 21))
    for grow, color in ((2.2, (24, 60, 26, 255)), (0, (66, 132, 44, 255))):
        for x, y, r in blobs:
            d.ellipse([(x - r * 1.15 - grow) * K, (y - r * .75 - grow) * K, (x + r * 1.15 + grow) * K, (y + r * .75 + grow) * K], fill=color)
    inside = im.getchannel("A")
    top = Image.new("RGBA", im.size, (0, 0, 0, 0))
    t = ImageDraw.Draw(top)
    for _ in range(170):
        x, y, r = rng.uniform(6, w - 6), rng.uniform(5, h - 5), rng.uniform(1.2, 3.6)
        t.ellipse([(x - r * 1.3) * K, (y - r * .8) * K, (x + r * 1.3) * K, (y + r * .8) * K],
                  fill=rng.choice([(98, 172, 58, 255), (126, 194, 70, 255), (46, 104, 38, 255), (80, 150, 50, 255)]))
    for _ in range(9):   # bubbles
        x, y, r = rng.uniform(16, w - 16), rng.uniform(12, h - 14), rng.uniform(1.4, 2.6)
        t.ellipse([(x - r) * K, (y - r) * K, (x + r) * K, (y + r) * K], fill=(196, 230, 150, 255), outline=(60, 110, 44, 255), width=K // 2)
    small = Image.new("RGBA", im.size, (0, 0, 0, 0))
    small.paste(top, (0, 0), Image.composite(top.getchannel("A"), Image.new("L", im.size, 0), inside.filter(ImageFilter.MinFilter(9))))
    im.alpha_composite(small)
    save(im, "dave_algae", (w, h))


for v in range(3):
    vine(v)
algae()
