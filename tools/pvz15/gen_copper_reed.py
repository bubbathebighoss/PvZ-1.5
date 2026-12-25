"""v5.11: a stand-in Copper Reed, drawn by Claude until Bubba draws one: mod-art/copper_reed_1.png (no rust), copper_reed_rust_1.png, copper_reed_2..3.png.
A lightning rod with a face on a coiled copper stem. Run: python tools/pvz15/gen_copper_reed.py, then gen_modart.py"""
import math
import os
import random
from PIL import Image, ImageChops, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
S = 8                       # drawn this much bigger, then scaled down
W, H = 66, 88
OUT = (58, 28, 14, 255)
# body, light side, dark side, leaves
NAMES = {0: "1", 1: "rust_1", 2: "2", 3: "3"}
LOOKS = {0: ((224, 126, 62), (255, 190, 130), (176, 84, 36), (206, 112, 54)),
         1: ((214, 116, 58), (240, 170, 114), (160, 76, 34), (190, 102, 50)),
         2: ((190, 100, 52), (222, 146, 96), (138, 66, 32), (160, 86, 44)),
         3: ((150, 78, 42), (178, 104, 62), (102, 50, 28), (120, 66, 40))}


def oval(d, cx, cy, rx, ry, fill, out=2.0):
    if out:
        d.ellipse([(cx - rx - out) * S, (cy - ry - out) * S, (cx + rx + out) * S, (cy + ry + out) * S], fill=OUT)
    d.ellipse([(cx - rx) * S, (cy - ry) * S, (cx + rx) * S, (cy + ry) * S], fill=fill)


def line(d, pts, wide, fill):
    p = [(x * S, y * S) for x, y in pts]
    d.line(p, fill=fill, width=round(wide * S), joint="curve")
    for x, y in (p[0], p[-1]):
        r = wide * S / 2
        d.ellipse([x - r, y - r, x + r, y + r], fill=fill)


def leaf(d, x, y, tipx, tipy, fat, fill, dark):
    def shape(grow):
        dx, dy = tipx - x, tipy - y
        n = math.hypot(dx, dy)
        px, py = -dy / n, dx / n
        pts = []
        for side in (1, -1):
            rng = range(0, 21) if side == 1 else range(20, -1, -1)
            for i in rng:
                t = i / 20
                w = (math.sin(math.pi * t ** 0.8) * fat + grow) * side
                e = (t - 0.5) * 2 * grow / n
                pts.append(((x + dx * (t + e) + px * w) * S, (y + dy * (t + e) + py * w) * S))
        return pts
    d.polygon(shape(1.8), fill=OUT)
    d.polygon(shape(0), fill=fill)
    line(d, [(x + (tipx - x) * 0.15, y + (tipy - y) * 0.15), (x + (tipx - x) * 0.8, y + (tipy - y) * 0.8)], 1.2, dark)


def draw(level):
    body, light, dark, leaves = [c + (255,) for c in LOOKS[level]]
    im = Image.new("RGBA", (W * S, H * S), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    # leaves on the ground
    for tip, fat in (((5, 77), 5), ((61, 77), 5), ((17, 84), 4.5), ((49, 84), 4.5)):
        leaf(d, 33, 79, *tip, fat, leaves, dark)
    # the coiled stem: a rod with a spring around it
    line(d, [(33, 78), (33, 52)], 7.5, OUT)
    line(d, [(33, 78), (33, 52)], 4.0, dark)
    for y in (75, 69, 63, 57):
        line(d, [(26.5, y + 1.6), (39.5, y - 1.6)], 6.2, OUT)
        line(d, [(26.5, y + 1.6), (39.5, y - 1.6)], 3.2, body)
        line(d, [(28, y + 0.6), (33, y - 0.6)], 1.1, light)
    # the rod on his head, with two little prongs
    for a, b in (((33, 24), (20, 13)), ((33, 24), (46, 13))):
        line(d, [a, b], 5.0, OUT)
        line(d, [a, b], 2.4, body)
        oval(d, *b, 2.0, 2.0, light, 1.4)
    d.polygon([(27.6 * S, 26 * S), (33 * S, 1 * S), (38.4 * S, 26 * S)], fill=OUT)
    d.polygon([(30.2 * S, 26 * S), (33 * S, 8 * S), (35.8 * S, 26 * S)], fill=light)
    d.polygon([(33 * S, 26 * S), (33 * S, 8 * S), (35.8 * S, 26 * S)], fill=body)
    # head
    oval(d, 33, 38, 16.5, 14.5, body)
    d.chord([17.5 * S, 24.5 * S, 48.5 * S, 52.2 * S], 20, 160, fill=dark)
    oval(d, 33, 36.5, 15.6, 12.4, body, 0)
    oval(d, 25.5, 29.5, 4.4, 2.6, light, 0)
    line(d, [(19, 46), (47, 46)], 1.0, dark)
    for x in (21, 45):   # bolts in his collar
        oval(d, x, 45.6, 1.4, 1.4, light, 0.8)

    # rust, only where there is copper already
    random.seed(level * 7 + 1)
    rust = Image.new("RGBA", im.size, (0, 0, 0, 0))
    r = ImageDraw.Draw(rust)
    kinds = {0: [], 1: [((124, 54, 24), 13, 2.8), ((196, 96, 32), 7, 2.0)], 2: [((112, 46, 20), 30, 3.2), ((214, 112, 36), 16, 2.2)],
             3: [((92, 40, 20), 26, 3.8), ((214, 112, 36), 22, 2.8), ((104, 158, 128), 13, 2.6)]}[level]
    for color, count, big in kinds:
        for _ in range(count):
            x, y = random.uniform(8, 58), random.choice([random.uniform(24, 50), random.uniform(10, 82)])
            for _ in range(5):
                q = random.uniform(0.35, 1) * big
                ox, oy = x + random.uniform(-big, big), y + random.uniform(-big, big) * 0.8
                r.ellipse([(ox - q) * S, (oy - q * 0.8) * S, (ox + q) * S, (oy + q * 0.8) * S], fill=color + (225,))
    inside = im.convert("RGB").convert("L").point(lambda v: 255 if v > 48 else 0)   # not over the dark edges
    rust.putalpha(ImageChops.multiply(rust.getchannel("A"), ImageChops.multiply(inside, im.getchannel("A"))))
    im.alpha_composite(rust)

    # face
    d = ImageDraw.Draw(im)
    for x, look in ((26.6, 1), (39.4, 1)):
        oval(d, x, 37, 4.6, 5.4, (255, 255, 250, 255), 1.3)
        oval(d, x + look, 37.8, 2.3, 2.9, (30, 20, 16, 255), 0)
        oval(d, x + look - 0.7, 36.6, 0.9, 0.9, (255, 255, 255, 255), 0)
        if level == 3:      # half shut, up to something
            d.chord([(x - 5.4) * S, 30.6 * S, (x + 5.4) * S, 43.4 * S], 195, 345, fill=dark)
    if level == 3:
        line(d, [(28, 46.8), (33, 48.4), (39.5, 45.2)], 1.7, OUT)
        for x in (31, 35.6):
            d.polygon([((x - 1.1) * S, 47.6 * S), ((x + 1.1) * S, 47.4 * S), (x * S, 50 * S)], fill=(250, 245, 225, 255))
    else:
        d.arc([28 * S, 41 * S, 38 * S, 48.6 * S], 20, 160, fill=OUT, width=round(1.7 * S))
    im = im.convert("RGBa").resize((W, H), Image.LANCZOS).convert("RGBA")
    im.save(os.path.join(HERE, "..", "..", "mod-art", "copper_reed_%s.png" % NAMES[level]))
    return im


ims = [draw(k) for k in (0, 1, 2, 3)]
print([i.size for i in ims], [i.getbbox() for i in ims])
