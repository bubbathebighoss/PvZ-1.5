#!/usr/bin/env python3
"""PvZ 1.5 (v5.00): draws Pot Fight's own pictures (mod-art/potfight_*.png). All made here with shapes, nothing
copied from anywhere. Run from the repo root, then tools/pvz15/gen_modart.py."""
import math
import os
import random
from PIL import Image, ImageDraw, ImageFilter

OUT = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), "mod-art")
S = 4   # drawn this many times bigger, then scaled down


def save(im, name):
    im.save(os.path.join(OUT, f"potfight_{name}.png"))
    print(name, im.size)


def small(im):
    return im.resize((im.width // S, im.height // S), Image.LANCZOS)


def sky():
    rnd = random.Random(15)
    im = Image.new("RGB", (800, 600))
    d = ImageDraw.Draw(im)
    stops = [(0, (9, 11, 38)), (0.45, (25, 30, 82)), (0.8, (58, 52, 122)), (1, (96, 70, 142))]
    for y in range(600):
        t = y / 599
        for (a, ca), (b, cb) in zip(stops, stops[1:]):
            if a <= t <= b:
                k = (t - a) / (b - a)
                d.line([(0, y), (800, y)], fill=tuple(round(ca[i] + (cb[i] - ca[i]) * k) for i in range(3)))
                break
    for _ in range(230):
        x, y = rnd.randrange(800), int(rnd.random() ** 1.5 * 560)
        c = rnd.randrange(110, 230)
        r = rnd.choice([0, 0, 0, 1])
        d.ellipse([x - r, y - r, x + r, y + r], fill=(c, c, min(255, c + 25)))
    # the moon, top left, with a glow
    glow = Image.new("L", (800, 600), 0)
    ImageDraw.Draw(glow).ellipse([70, 65, 210, 205], fill=120)
    im.paste((190, 200, 255), mask=glow.filter(ImageFilter.GaussianBlur(28)))
    m = Image.new("RGBA", (100 * S, 100 * S), (0, 0, 0, 0))
    md = ImageDraw.Draw(m)
    md.ellipse([4, 4, 100 * S - 4, 100 * S - 4], fill=(243, 240, 214, 255))
    for x, y, r in [(30, 34, 10), (62, 26, 6), (68, 58, 13), (38, 68, 8), (50, 47, 4), (22, 56, 5)]:
        md.ellipse([(x - r) * S, (y - r) * S, (x + r) * S, (y + r) * S], fill=(222, 215, 184, 255))
        md.ellipse([(x - r + 1.5) * S, (y - r + 2) * S, (x + r) * S, (y + r) * S], fill=(230, 224, 194, 255))
    m = small(m)
    im.paste(m, (90, 85), m)
    save(im.convert("RGBA"), "sky")


def clouds():
    for n, seed in enumerate((3, 8)):
        rnd = random.Random(seed)
        w, h = 300, 110
        im = Image.new("L", (w * 2, h * 2), 0)
        d = ImageDraw.Draw(im)
        for i in range(11):
            t = i / 10
            r = (16 + 26 * math.sin(math.pi * t) * rnd.uniform(0.75, 1.1)) * 2
            x, y = (32 + t * (w - 64)) * 2, (h - 34) * 2 - r * 0.45
            d.ellipse([x - r, y - r, x + r, y + r], fill=255)
        d.rounded_rectangle([44, (h - 50) * 2, w * 2 - 44, (h - 18) * 2], 30, fill=255)
        im = im.filter(ImageFilter.GaussianBlur(5)).resize((w, h), Image.LANCZOS)
        out = Image.new("RGBA", (w, h))
        px, mk = out.load(), im.load()
        for y in range(h):
            k = y / h
            for x in range(w):
                px[x, y] = (round(150 - 60 * k), round(150 - 65 * k), round(205 - 55 * k), round(mk[x, y] * 0.75))
        save(out, f"cloud_{n + 1}")


def wrench():
    w, h = 64, 26
    im = Image.new("RGBA", (w * S, h * S), (0, 0, 0, 0))

    def shape(d, grow, fill):
        g = grow * S
        d.rounded_rectangle([16 * S - g, 9.5 * S - g, 50 * S + g, 16.5 * S + g], 2 * S, fill=fill)
        d.ellipse([3 * S - g, 2.5 * S - g, 24 * S + g, 23.5 * S + g], fill=fill)
        d.ellipse([44 * S - g, 4.5 * S - g, 61 * S + g, 21.5 * S + g], fill=fill)
    d = ImageDraw.Draw(im)
    shape(d, 1.4, (38, 42, 54, 255))
    shape(d, 0, (158, 168, 184, 255))
    d.rounded_rectangle([18 * S, 10.2 * S, 48 * S, 12 * S], S, fill=(214, 222, 234, 255))
    d.rounded_rectangle([20 * S, 13 * S, 46 * S, 14.6 * S], S, fill=(116, 126, 144, 255))
    # the open jaw and the ring's hole are cut out, with dark rims
    d.polygon([(0, 8 * S), (13 * S, 8 * S), (16 * S, 13 * S), (13 * S, 18 * S), (0, 18 * S)], fill=(38, 42, 54, 255))
    d.ellipse([48 * S, 8.5 * S, 57 * S, 17.5 * S], fill=(38, 42, 54, 255))
    hole = Image.new("L", im.size, 0)
    hd = ImageDraw.Draw(hole)
    hd.polygon([(0, 9.4 * S), (12.4 * S, 9.4 * S), (14.4 * S, 13 * S), (12.4 * S, 16.6 * S), (0, 16.6 * S)], fill=255)
    hd.ellipse([49.4 * S, 9.9 * S, 55.6 * S, 16.1 * S], fill=255)
    im.paste((0, 0, 0, 0), mask=hole)
    save(small(im), "wrench")


def sparks():
    for n in range(3):
        rnd = random.Random(40 + n)
        im = Image.new("RGBA", (72 * S, 72 * S), (0, 0, 0, 0))
        glow = Image.new("RGBA", im.size, (0, 0, 0, 0))
        for i in range(7):
            a = i * 2 * math.pi / 7 + rnd.uniform(-0.3, 0.3)
            pts, r = [], 12
            while r < 35:
                b = a + rnd.uniform(-0.3, 0.3)
                pts.append(((36 + r * math.cos(b)) * S, (36 + r * math.sin(b)) * S))
                r += 6
            ImageDraw.Draw(glow).line(pts, fill=(70, 180, 255, 255), width=4 * S, joint="curve")
            ImageDraw.Draw(im).line(pts, fill=(235, 250, 255, 255), width=int(1.6 * S), joint="curve")
        save(small(Image.alpha_composite(glow.filter(ImageFilter.GaussianBlur(5)), im)), f"spark_{n}")


def beam_and_glow():
    im = Image.new("RGBA", (16, 120))
    px = im.load()
    for y in range(120):
        d = abs(y - 59.5) / 60
        a = 1 if d < 0.5 else max(0, 1 - (d - 0.5) / 0.5) ** 1.6
        core = max(0.0, min(1.0, (0.62 - d) / 0.25))
        for x in range(16):
            px[x, y] = (round(120 + 135 * core), round(205 + 50 * core), 255, round(255 * a))
    save(im, "beam")
    im = Image.new("RGBA", (128, 128))
    px = im.load()
    for y in range(128):
        for x in range(128):
            d = math.hypot(x - 63.5, y - 63.5) / 64
            px[x, y] = (255, 255, 255, round(255 * max(0, 1 - d) ** 1.8))
    save(im, "glow")


def drone():
    # the frame under the pot with a motor at each end; the blades are drawn on top (3 frames)
    w, h = 120, 34
    im = Image.new("RGBA", (w * S, h * S), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)

    def box(x0, y0, x1, y1, r, c):
        d.rounded_rectangle([(x0 - 1.3) * S, (y0 - 1.3) * S, (x1 + 1.3) * S, (y1 + 1.3) * S], (r + 1) * S, fill=(26, 28, 38, 255))
        d.rounded_rectangle([x0 * S, y0 * S, x1 * S, y1 * S], r * S, fill=c)
    box(14, 14, 106, 20, 3, (92, 100, 118, 255))
    d.rounded_rectangle([16 * S, 15 * S, 104 * S, 16.6 * S], S, fill=(140, 150, 170, 255))
    for x in (14, 106):
        box(x - 3, 3, x + 3, 12, 1, (70, 76, 92, 255))
        box(x - 7, 11, x + 7, 24, 3, (196, 60, 48, 255))
        d.rounded_rectangle([(x - 5) * S, 12.5 * S, (x + 5) * S, 15 * S], S, fill=(240, 120, 100, 255))
    save(small(im), "drone")
    for n, half in enumerate((28, 17, 6)):
        im = Image.new("RGBA", (64 * S, 14 * S), (0, 0, 0, 0))
        d = ImageDraw.Draw(im)
        d.ellipse([4 * S, 3 * S, 60 * S, 11 * S], fill=(200, 215, 240, 60))   # the blur of the spinning blades
        d.ellipse([(32 - half - 1) * S, 4 * S, (32 + half + 1) * S, 10 * S], fill=(26, 28, 38, 255))
        d.ellipse([(32 - half) * S, 5 * S, (32 + half) * S, 9 * S], fill=(222, 228, 238, 255))
        d.ellipse([29.5 * S, 3.5 * S, 34.5 * S, 10.5 * S], fill=(60, 66, 82, 255))
        save(small(im), f"rotor_{n}")


def flame():
    for n, ln in enumerate((58, 48)):
        im = Image.new("RGBA", (36 * S, 64 * S), (0, 0, 0, 0))
        d = ImageDraw.Draw(im)
        for wd, l, c in ((16, ln, (255, 120, 20, 220)), (11, ln * 0.74, (255, 190, 40, 255)), (6, ln * 0.45, (255, 250, 200, 255))):
            pts = [(18 + wd * math.sin(math.pi * min(1, t * 0.5 + 0.5)) * (1 - t ** 2.2), t * l) for t in [i / 24 for i in range(25)]]
            d.polygon([(x * S, y * S) for x, y in pts] + [((36 - x) * S, y * S) for x, y in reversed(pts)], fill=c)
        save(small(im.filter(ImageFilter.GaussianBlur(3))), f"flame_{n}")


sky(); clouds(); wrench(); sparks(); beam_and_glow(); drone(); flame()
