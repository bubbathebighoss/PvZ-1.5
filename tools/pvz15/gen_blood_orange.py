"""v4.60: Bubba's animated Blood Orange, cut off his red roof and cleaned of the GIF's dots:
mod-art/blood_orange_0..9.png (floating), blood_orange_big_0..2.png (swelling up before he blows) and
blood_orange.png (the seed packet). The shadow in the picture is left out: the game draws its own.
Run: python tools/pvz15/gen_blood_orange.py, then gen_modart.py"""
import os
import numpy as np
from PIL import Image, ImageDraw, ImageFilter
from gen_pult_shroom import finish, grow, pieces

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
BOX = (56, 18, 134, 94)         # where he floats in the picture, above his shadow
FRAMES = 10
SCALE = 1.2


INK = (34, 8, 6)


def oval(shape, cx, cy, rx, ry):
    y, x = np.mgrid[0:shape[0], 0:shape[1]]
    return ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 <= 1.0


def find_orange(dark):
    """the oval whose outline is the darkest: his red side is the roof's color, so color can't find it"""
    turn = np.linspace(0, 2 * np.pi, 90, endpoint=False)
    best = None
    for cy in np.arange(43, 50, 0.5):
        for cx in np.arange(36, 43, 0.5):
            for rx in np.arange(26, 30, 0.5):
                for ry in np.arange(24, 28.5, 0.5):
                    x = np.clip(np.rint(cx + rx * np.cos(turn)).astype(int), 0, dark.shape[1] - 1)
                    y = np.clip(np.rint(cy + ry * np.sin(turn)).astype(int), 0, dark.shape[0] - 1)
                    light = dark[y, x].mean()
                    if best is None or light < best[0]:
                        best = (light, cx, cy, rx, ry)
    return best[1:]


def cut(frame):
    im = frame.convert("RGB").crop(BOX)
    soft = np.asarray(im.filter(ImageFilter.GaussianBlur(0.8))).astype(int)
    r, g, b = soft[..., 0], soft[..., 1], soft[..., 2]
    cx, cy, rx, ry = find_orange(soft.max(axis=2))
    body = oval(r.shape, cx, cy, rx, ry)
    green = (g > r * 0.85) & (g - b > 18)
    green[int(cy - ry) + 6:] = False                 # not his eyebrows
    leaves = np.zeros_like(green)
    for p in pieces(green):
        if len(p) >= 8:
            for y, x in p:
                leaves[y, x] = True
    leaves = ~grow(~grow(leaves, 1), 1)
    inside = leaves | oval(r.shape, cx, cy, rx - 1.0, ry - 1.0)
    stems = Image.new("L", im.size, 0)               # from his top to each leaf
    for p in pieces(leaves):
        near = min(p, key=lambda q: abs(q[1] - cx) + abs(q[0] - cy + ry))
        ImageDraw.Draw(stems).line([(cx, cy - ry + 1), (near[1], near[0])], fill=255, width=2)
    whole = grow(leaves) | body | (np.asarray(stems) > 0)
    px = np.zeros(body.shape + (4,), np.uint8)
    px[..., :3] = INK
    px[whole, 3] = 255
    px[inside, :3] = np.asarray(im.filter(ImageFilter.GaussianBlur(0.6)))[inside]
    return Image.fromarray(px)


def main():
    src = Image.open(os.path.join(HERE, "blood_orange_original.gif"))
    cuts = []
    for k in range(FRAMES):
        src.seek(k * src.n_frames // FRAMES)
        cuts.append(cut(src))
    boxes = [c.getbbox() for c in cuts]
    box = (min(b[0] for b in boxes), min(b[1] for b in boxes), max(b[2] for b in boxes), max(b[3] for b in boxes))
    cuts = [c.crop(box) for c in cuts]
    w, h = cuts[0].size
    for k, c in enumerate(cuts):
        finish(c, (round(w * SCALE), round(h * SCALE))).save(os.path.join(OUT, f"blood_orange_{k}.png"))
    for k, s in enumerate((1.1, 1.22, 1.36)):
        finish(cuts[0], (round(w * SCALE * s), round(h * SCALE * s))).save(os.path.join(OUT, f"blood_orange_big_{k}.png"))
    one = cuts[0].crop(cuts[0].getbbox())
    finish(one, (round(one.width * SCALE), round(one.height * SCALE))).save(os.path.join(OUT, "blood_orange.png"))


if __name__ == "__main__":
    main()
