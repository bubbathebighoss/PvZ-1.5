"""v4.63: cuts Bubba's animated Volt-shroom off its night lawn, the lawn between the bars of his cage too, for mod-art/:
volt_shroom_0..11.png and volt_shroom.png (seed packet). Run: python tools/pvz15/gen_volt_shroom.py, then gen_modart.py"""
import os
import numpy as np
from PIL import Image, ImageFilter
from gen_pult_shroom import finish, grow, pieces

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
BOX = (48, 26, 142, 118)
FRAMES = 12
SCALE = 1.08


def cut(frame):
    im = frame.convert("RGB").crop(BOX)
    soft = np.asarray(im.filter(ImageFilter.GaussianBlur(0.8))).astype(int)
    r, g, b = soft[..., 0], soft[..., 1], soft[..., 2]
    ink = (r - g > 14) | (r > 105) | ((b - g > 26) & (b > 95))                 # purple and pink cage, pale stem; the night lawn is green and blue
    him = np.zeros_like(ink)
    for p in pieces(ink):
        if len(p) >= 25:
            for y, x in p:
                him[y, x] = True
    for hole in pieces(~him):
        if len(hole) < 12:
            for y, x in hole:
                him[y, x] = True
    ring = grow(him)
    # the dark room behind his face stays dark, the gaps in the cage are open
    ys, xs = np.nonzero(him)
    mx, bottom = (xs.min() + xs.max()) / 2, ys.max()
    yy, xx = np.mgrid[0:him.shape[0], 0:him.shape[1]]
    room = ((xx - mx) / 13.0) ** 2 + ((yy - (bottom - 19)) / 19.0) ** 2 < 1
    rgb = np.asarray(im.filter(ImageFilter.GaussianBlur(0.6)))
    out = np.zeros(him.shape + (4,), np.uint8)
    out[..., :3] = (16, 4, 24)
    out[ring | room, 3] = 255
    out[him, :3] = rgb[him]
    return Image.fromarray(out)


def main():
    src = Image.open(os.path.join(HERE, "volt_shroom_original.gif"))
    cuts = []
    for i in range(FRAMES):
        src.seek(i * src.n_frames // FRAMES)
        cuts.append(cut(src))
    b = [c.getbbox() for c in cuts]
    box = (min(x[0] for x in b), min(x[1] for x in b), max(x[2] for x in b), max(x[3] for x in b))
    for i, c in enumerate(cuts):
        c = c.crop(box)
        c = finish(c, (round(c.width * SCALE), round(c.height * SCALE)))
        c.save(os.path.join(OUT, f"volt_shroom_{i}.png"))
    cuts[0].crop(cuts[0].getbbox()).save(os.path.join(OUT, "volt_shroom.png"))
    print(box, c.size)


if __name__ == "__main__":
    main()
