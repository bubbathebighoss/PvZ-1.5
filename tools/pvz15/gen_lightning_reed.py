"""v4.62: Bubba's animated Lightning Reed, cut off the lawn and cleaned of the GIF's dots:
mod-art/lightning_reed_0..12.png (standing), lightning_reed_zap_0..2.png (sparks on his antenna, for a zap) and
lightning_reed.png (the seed packet). The lawn's shadow between his leaves is left out: the game draws its own.
Run: python tools/pvz15/gen_lightning_reed.py, then gen_modart.py"""
import os
import numpy as np
from PIL import Image, ImageDraw, ImageFilter
from gen_pult_shroom import finish, grow, pieces

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
BOX = (56, 14, 132, 118)        # where he stands in the picture
IDLE = [k for k in range(0, 52, 4)]
ZAP = [34, 36, 38]
SCALE = 1.05
INK = (18, 14, 10)


GREEN = (92, 170, 40)
# his three leaves don't move, so they are traced by hand (in BOX) and colored from all the frames averaged
LEAVES = [
    [(41, 85), (43, 78), (47, 75), (52, 73), (58, 74), (62, 78), (64, 84), (62, 89), (61, 88), (61, 84), (58, 81), (54, 79), (48, 79), (44, 82)],
    [(16, 98), (15, 90), (17, 84), (21, 80), (27, 78), (33, 79), (38, 82), (41, 88), (38, 88), (33, 86), (26, 85), (21, 87), (19, 91), (18, 98)],
    [(40, 88), (42, 83), (46, 80), (50, 79), (54, 81), (57, 85), (57, 90), (54, 95), (51, 98), (48, 98), (52, 93), (53, 89), (50, 86), (46, 86), (43, 88)]]
UP = 6


def leaves(average):
    """drawn big, so the outline comes out smooth"""
    big = average.resize((average.width * UP, average.height * UP), Image.BICUBIC).convert("RGBA")
    out = Image.new("RGBA", big.size, (0, 0, 0, 0))
    for leaf in LEAVES:
        points = [(x * UP, y * UP) for x, y in leaf]
        mask = Image.new("L", big.size, 0)
        ImageDraw.Draw(mask).polygon(points, fill=255)
        out.paste(big, (0, 0), mask)
        ImageDraw.Draw(out).line(points + points[:2], fill=INK + (255,), width=int(1.3 * UP), joint="curve")
    return out


def hull(points):
    """his head is one round piece, so its outline is the shape around all of it (right eye and eyebrow too)"""
    points = sorted(set(points))
    out = []
    for run in (points, points[::-1]):
        part = []
        for q in run:
            while len(part) > 1 and (part[-1][0] - part[-2][0]) * (q[1] - part[-2][1]) - (part[-1][1] - part[-2][1]) * (q[0] - part[-2][0]) <= 0:
                part.pop()
            part.append(q)
        out += part[:-1]
    return out


def cut(frame, base):
    im = frame.convert("RGB").crop(BOX)
    soft = np.asarray(im.filter(ImageFilter.GaussianBlur(0.8))).astype(int)
    r, g, b = soft[..., 0], soft[..., 1], soft[..., 2]
    around = hull([(x, y) for y, x in max(pieces(r - g > 6), key=len)])
    mask = Image.new("L", im.size, 0)
    ImageDraw.Draw(mask).polygon(around, fill=255)
    head = np.asarray(mask) > 0
    ys, xs = np.nonzero(head)
    top = ys.min()
    # the antenna and the sparks above it: whatever isn't lawn
    lawn = (g - np.maximum(r, b) > 40) & (g > 75)
    above = np.zeros_like(head)
    for p in pieces(~lawn & (np.arange(r.shape[0])[:, None] < top + 4) & ~head):
        if len(p) >= 5 and min(abs(x - xs.mean()) for _, x in p) < 14:
            for y, x in p:
                above[y, x] = True
    rgb = np.asarray(im.filter(ImageFilter.GaussianBlur(0.6))).astype(float)
    gray = rgb.mean(axis=2)
    spark = above & (g > 165) & (np.minimum(g, b) - r > 22)
    px = np.zeros(r.shape + (4,), np.uint8)
    metal = above & ~spark
    px[metal, :3] = np.clip(gray[metal][:, None] * [1.0, 1.0, 1.06], 0, 255)
    px[above, 3] = 255
    px[grow(metal) & ~above] = INK + (200,)
    px[head, :3] = rgb[head]
    px[head, 3] = 255
    px[spark] = (190, 245, 255, 255)
    px[spark & (gray > 195)] = (250, 255, 255, 255)
    # the zigzag stem, from under his head to the leaves
    low = head[ys.max() - 1].nonzero()[0].mean()
    out = Image.new("RGBA", base.size, (0, 0, 0, 0))
    d = ImageDraw.Draw(out)
    line = [((x + 0.5) * UP, (y + 0.5) * UP) for x, y in ((low + 1, ys.max() - 2), (41.5, 73), (34, 74), (40, 86))]
    d.line(line, fill=INK + (255,), width=int(5.2 * UP), joint="curve")
    d.line(line, fill=GREEN + (255,), width=int(2.6 * UP), joint="curve")
    out.alpha_composite(base)
    out.alpha_composite(Image.fromarray(px).resize(out.size, Image.BICUBIC))
    around = [((x + 0.5) * UP, (y + 0.5) * UP) for x, y in around]
    back = Image.new("RGBA", out.size, (0, 0, 0, 0))
    ImageDraw.Draw(back).line(around + around[:2], fill=INK + (255,), width=int(1.6 * UP), joint="curve")
    glow = np.zeros_like(px)
    glow[spark] = px[spark]
    back.alpha_composite(Image.fromarray(glow).resize(out.size, Image.BICUBIC))   # sparks in front of his outline
    out.alpha_composite(back)
    return out


def main():
    src = Image.open(os.path.join(HERE, "lightning_reed_original.gif"))
    frames = []
    for k in range(src.n_frames):
        src.seek(k)
        frames.append(np.asarray(src.convert("RGB").crop(BOX)).astype(float))
    base = leaves(Image.fromarray(np.mean(frames, axis=0).astype(np.uint8)))
    cuts = {}
    for k in IDLE + ZAP:
        src.seek(k)
        cuts[k] = cut(src, base)
    boxes = [c.getbbox() for c in cuts.values()]
    box = (min(b[0] for b in boxes), min(b[1] for b in boxes), max(b[2] for b in boxes), max(b[3] for b in boxes))
    names = [(f"lightning_reed_{i}", k) for i, k in enumerate(IDLE)] + [(f"lightning_reed_zap_{i}", k) for i, k in enumerate(ZAP)]
    for name, k in names:
        c = cuts[k].crop(box)
        finish(c, (round(c.width * SCALE / UP), round(c.height * SCALE / UP))).save(os.path.join(OUT, name + ".png"))
    one = cuts[0].crop(cuts[0].getbbox())
    finish(one, (round(one.width * SCALE / UP), round(one.height * SCALE / UP))).save(os.path.join(OUT, "lightning_reed.png"))


if __name__ == "__main__":
    main()
