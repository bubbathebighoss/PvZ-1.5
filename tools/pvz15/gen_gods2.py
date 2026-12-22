# PvZ 1.5 (v4.06): placeholder pictures for the Pea Vine, Holy Vine and Lunar-shroom (Bubba sent no pictures yet).
# Drawn at 4x and shrunk, so the edges are smooth. -> mod-art/pea_vine.png, holy_vine.png, lunar_shroom.png
import math
from PIL import Image, ImageDraw, ImageFilter
S = 4

def finish(im, name, h):
    im = im.crop(im.getbbox())
    im = im.resize((round(im.width * h / im.height), h), Image.LANCZOS)
    im.save("mod-art/%s.png" % name)
    print(name, im.size)

def vine(name, stem, dark, leaf, head):
    # an arch of vine around the tile (the plant it is on shows through the middle), a little head on top
    W, H = 88 * S, 92 * S
    im = Image.new("RGBA", (W, H))
    d = ImageDraw.Draw(im)
    def curve(x0, side):
        pts = []
        for i in range(0, 101):
            t = i / 100
            y = H - 4 * S - t * (H - 44 * S)
            x = x0 + side * (math.sin(t * math.pi * 2.6) * 5 * S - t * 14 * S)
            pts.append((x, y))
        return pts
    for side, x0 in ((1, 12 * S), (-1, W - 12 * S)):
        pts = curve(x0, side)
        d.line(pts, fill=dark, width=8 * S, joint="curve")
        d.line(pts, fill=stem, width=5 * S, joint="curve")
        for k in range(12, 100, 17):
            x, y = pts[k]
            lx = x + side * 9 * S
            d.ellipse((min(x, lx) - 2 * S, y - 5 * S, max(x, lx) + 2 * S, y + 4 * S), fill=leaf, outline=dark, width=S)
    # the arch over the top
    cx = W / 2
    top = []
    for i in range(0, 61):
        a = math.pi * i / 60
        top.append((cx - math.cos(a) * (W / 2 - 26 * S), 44 * S - math.sin(a) * 10 * S))
    d.line(top, fill=dark, width=8 * S, joint="curve")
    d.line(top, fill=stem, width=5 * S, joint="curve")
    head(d, cx, 32 * S)
    return im

def pea_head(d, cx, cy):
    g, dg = (110, 200, 60, 255), (40, 100, 20, 255)
    d.ellipse((cx - 14 * S, cy - 14 * S, cx + 14 * S, cy + 14 * S), fill=g, outline=dg, width=2 * S)
    d.rectangle((cx + 8 * S, cy - 6 * S, cx + 22 * S, cy + 6 * S), fill=g, outline=dg, width=2 * S)
    d.ellipse((cx + 17 * S, cy - 8 * S, cx + 25 * S, cy + 8 * S), fill=(60, 120, 30, 255), outline=dg, width=2 * S)
    d.ellipse((cx - 2 * S, cy - 8 * S, cx + 6 * S, cy + 1 * S), fill=(0, 0, 0, 255))
    d.ellipse((cx, cy - 7 * S, cx + 3 * S, cy - 4 * S), fill=(255, 255, 255, 255))
    d.polygon([(cx - 10 * S, cy - 12 * S), (cx - 20 * S, cy - 20 * S), (cx - 4 * S, cy - 15 * S)], fill=(80, 170, 40, 255), outline=dg)

def holy_head(d, cx, cy):
    gold, dgold = (255, 225, 90, 255), (170, 120, 20, 255)
    d.ellipse((cx - 18 * S, cy - 28 * S, cx + 18 * S, cy - 18 * S), outline=(255, 245, 150, 255), width=3 * S)   # halo
    d.ellipse((cx - 12 * S, cy - 12 * S, cx + 12 * S, cy + 12 * S), fill=(255, 250, 220, 255), outline=dgold, width=2 * S)
    for a in range(0, 360, 45):   # a little flower of light
        r = math.radians(a)
        x, y = cx + math.cos(r) * 15 * S, cy + math.sin(r) * 15 * S
        d.ellipse((x - 5 * S, y - 5 * S, x + 5 * S, y + 5 * S), fill=gold, outline=dgold, width=S)
    d.ellipse((cx - 7 * S, cy - 7 * S, cx + 7 * S, cy + 7 * S), fill=(255, 240, 160, 255), outline=dgold, width=S)
    d.ellipse((cx - 4 * S, cy - 3 * S, cx - 1 * S, cy + 1 * S), fill=(60, 40, 0, 255))
    d.ellipse((cx + 1 * S, cy - 3 * S, cx + 4 * S, cy + 1 * S), fill=(60, 40, 0, 255))

pv = vine("pea_vine", (100, 190, 50, 230), (35, 90, 20, 255), (130, 210, 70, 235), pea_head)
finish(pv, "pea_vine", 84)
hv = vine("holy_vine", (255, 230, 120, 230), (160, 110, 20, 255), (255, 250, 200, 235), holy_head)
glow = hv.filter(ImageFilter.GaussianBlur(4 * S))
r, g, b, a = glow.split()
glow = Image.merge("RGBA", (r.point(lambda v: 255), g.point(lambda v: 240), b.point(lambda v: 150), a.point(lambda v: v // 2)))
hv = Image.alpha_composite(glow, hv)
finish(hv, "holy_vine", 84)

# Lunar-shroom: a pale stem, a night-blue cap with a yellow crescent moon and stars, sleepy-proud eyes
W, H = 90 * S, 96 * S
im = Image.new("RGBA", (W, H))
d = ImageDraw.Draw(im)
cx = W / 2
d.rounded_rectangle((cx - 16 * S, 46 * S, cx + 16 * S, 92 * S), radius=10 * S, fill=(225, 225, 245, 255), outline=(90, 90, 140, 255), width=2 * S)
d.ellipse((cx - 10 * S, 58 * S, cx - 5 * S, 66 * S), fill=(30, 20, 60, 255))
d.ellipse((cx + 5 * S, 58 * S, cx + 10 * S, 66 * S), fill=(30, 20, 60, 255))
d.line((cx - 12 * S, 56 * S, cx - 4 * S, 58 * S), fill=(30, 20, 60, 255), width=2 * S)
d.line((cx + 4 * S, 58 * S, cx + 12 * S, 56 * S), fill=(30, 20, 60, 255), width=2 * S)
d.arc((cx - 6 * S, 66 * S, cx + 6 * S, 76 * S), 20, 160, fill=(30, 20, 60, 255), width=2 * S)
d.pieslice((cx - 42 * S, 6 * S, cx + 42 * S, 86 * S), 180, 360, fill=(50, 50, 140, 255), outline=(20, 20, 70, 255), width=2 * S)
d.rectangle((cx - 41 * S, 44 * S, cx + 41 * S, 48 * S), fill=(40, 40, 110, 255))
# crescent moon
d.ellipse((cx - 14 * S, 14 * S, cx + 12 * S, 40 * S), fill=(255, 235, 120, 255))
d.ellipse((cx - 6 * S, 10 * S, cx + 18 * S, 36 * S), fill=(50, 50, 140, 255))
for (sx, sy, sr) in ((-28, 30, 3), (24, 22, 3), (30, 38, 2), (-18, 16, 2), (8, 40, 2)):
    x, y = cx + sx * S, sy * S
    pts = []
    for k in range(10):
        rr = sr * S * (2.2 if k % 2 == 0 else 0.9)
        an = math.pi / 2 + k * math.pi / 5
        pts.append((x + math.cos(an) * rr, y - math.sin(an) * rr))
    d.polygon(pts, fill=(255, 250, 200, 255))
# finish(im, "lunar_shroom", 80)   # v4.07: replaced by Bubba's picture (gen_gods_sprite.py)

# the mini moon (her Plant Food), round with craters
M = 64 * S
im = Image.new("RGBA", (M, M))
d = ImageDraw.Draw(im)
d.ellipse((2 * S, 2 * S, M - 2 * S, M - 2 * S), fill=(215, 215, 200, 255), outline=(120, 120, 110, 255), width=2 * S)
for (x, y, r) in ((20, 22, 7), (40, 36, 9), (24, 44, 5), (44, 16, 4)):
    d.ellipse(((x - r) * S, (y - r) * S, (x + r) * S, (y + r) * S), fill=(170, 170, 155, 255), outline=(130, 130, 120, 255), width=S)
im = im.resize((40, 40), Image.LANCZOS)
im.save("mod-art/mini_moon.png")
print("mini_moon", im.size)
