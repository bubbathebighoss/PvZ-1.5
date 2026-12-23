"""v4.55: the Pult-shroom's color-changing skin, from Bubba's gray one (cut off its night lawn), and painted in the colors
Bubba showed on the roof: orange-red, brown, red and green. mod-art/pult_skin_<color 0..4>_<0..6>.png: 4 standing (his little
cap goes up and down), 3 throwing; pult_shroom_gray.png is the seed packet's.
Run: python tools/pvz15/gen_pult_shroom_skin.py, then gen_modart.py"""
import os
import numpy as np
from PIL import Image, ImageDraw, ImageFilter
from gen_pult_shroom import grow, pieces, finish

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
BOX = (17, 38, 97, 93)
SCALE = 1.1
PAD = 34
JOINT = (35.0, 23.0)
ANGLES = (0, 5, 10, 15, 45, 90, 125)
COLORS = [None, (222, 92, 44), (112, 66, 52), (214, 34, 52), (52, 176, 74)]


def cut():
    im = Image.open(os.path.join(HERE, "pult_shroom_skin_original.webp")).convert("RGB").crop(BOX)
    a = np.asarray(im).astype(int)
    r = a[..., 0]
    ink = r > 34                                        # the lawn has nearly no red in it
    keep = np.zeros_like(ink)
    for p in pieces(ink):
        if len(p) >= 25:
            for y, x in p:
                keep[y, x] = True
    body = ~grow(~grow(keep, 2), 2)
    ring = grow(body)
    px = np.zeros(a.shape[:2] + (4,), np.uint8)
    px[ring] = (14, 12, 16, 255)
    px[body, :3] = a[body]
    return px


def paint(px, color):
    if color is None:
        return px
    a = px[..., :3].astype(float)
    spread = a.max(-1) - a.min(-1)
    gray = np.clip(1.0 - (spread - 14) / 22.0, 0, 1)    # the caps are gray; the stem is green and the glow purple
    light = a.mean(-1) / 150.0
    c = np.array(color, float)
    tint = np.where(light[..., None] <= 1, c * light[..., None], c + (255 - c) * np.clip(light[..., None] - 1, 0, 1) * 0.8)
    out = px.copy()
    out[..., :3] = np.clip(a * (1 - gray[..., None]) + tint * gray[..., None], 0, 255)
    return out


def main():
    base = np.pad(cut(), ((PAD, 0), (PAD, PAD), (0, 0)))
    h, w = base.shape[:2]
    yy, xx = np.mgrid[0:h, 0:w]
    jx, jy = JOINT[0] + PAD, JOINT[1] + PAD
    small = (xx <= jx) & ~((xx > jx - 6) & (yy > jy + 4))
    looks = []
    for color in COLORS:
        px = paint(base, color)
        cap, rest = px.copy(), px.copy()
        cap[~small] = 0
        rest[small] = 0
        for p in pieces(rest[..., 3] > 0):
            if len(p) < 30:
                for y, x in p:
                    rest[y, x] = 0
        row = []
        for angle in ANGLES:
            turned = Image.fromarray(cap).resize((w * 4, h * 4), Image.BICUBIC).rotate(-angle, Image.BICUBIC, center=(jx * 4, jy * 4)).resize((w, h), Image.BOX)
            im = Image.fromarray(rest)
            im.alpha_composite(turned)
            if color is not None:                       # the little leaf he has on the roof
                big = Image.new("RGBA", (w * 4, h * 4))
                d = ImageDraw.Draw(big)
                x, y = (jx + 1) * 4, (jy - 5) * 4
                for grow_by, c in ((3, (14, 30, 14, 255)), (0, (40, 140, 60, 255))):
                    d.ellipse((x - 14 - grow_by, y - 8 - grow_by, x + 2 + grow_by, y + 2 + grow_by), fill=c)
                    d.ellipse((x - 2 - grow_by, y - 14 - grow_by, x + 16 + grow_by, y - 2 + grow_by), fill=c)
                im.alpha_composite(big.resize((w, h), Image.BOX))
            row.append(im)
        looks.append(row)
    boxes = [im.getbbox() for row in looks for im in row]
    still = looks[0][0].getbbox()
    mid = (still[0] + still[2]) // 2
    half = max(mid - min(b[0] for b in boxes), max(b[2] for b in boxes) - mid)
    top, feet = min(b[1] for b in boxes), max(b[3] for b in boxes)
    for c, row in enumerate(looks):
        for i, im in enumerate(row):
            im = im.crop((mid - half, top, mid + half, feet))
            im = finish(im, (round(im.width * SCALE), round(im.height * SCALE)))
            im.save(os.path.join(OUT, f"pult_skin_{c}_{i}.png"))
            if c == 0 and i == 0:
                im.crop(im.getbbox()).save(os.path.join(OUT, "pult_shroom_gray.png"))
    print(im.size)


if __name__ == "__main__":
    main()
