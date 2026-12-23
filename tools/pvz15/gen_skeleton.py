"""v4.58: cuts Bubba's Skeleton Zombie (a gif on a day lawn) out of the grass for mod-art/: skeleton_0..11, and makes his bone pile
small enough for the lawn: skeleton_pile. Run: python tools/pvz15/gen_skeleton.py, then gen_modart.py"""
import os
import numpy as np
from PIL import Image, ImageFilter
from gen_pult_shroom import finish, grow, pieces

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
FRAMES = 12
PILE_WIDE = 104


def cut(im):
    soft = np.asarray(im.filter(ImageFilter.GaussianBlur(0.8))).astype(int)
    r, g, b = soft[..., 0], soft[..., 1], soft[..., 2]
    grass = ((g > r * 1.45) & (g > b * 1.35) & (g > 28)) | (g > np.maximum(r, b) + 45)
    him = ~grass
    him[:3] = him[-3:] = False
    him[:, :2] = him[:, -2:] = False
    body = np.zeros_like(him)
    for y, x in max(pieces(him), key=len):
        body[y, x] = True
    for hole in pieces(~body):
        if len(hole) < 14:                            # dots of the gif; bigger gaps are the lawn between his bones
            for y, x in hole:
                body[y, x] = True
    mask = Image.fromarray((body * 255).astype(np.uint8)).filter(ImageFilter.MedianFilter(3))
    a = np.asarray(Image.blend(im, im.filter(ImageFilter.GaussianBlur(0.8)), 0.6)).astype(int).copy()
    top = np.maximum(a[..., 0], a[..., 2])
    a[..., 1] = np.minimum(a[..., 1], top + 6)        # no green light on his edge
    res = Image.fromarray(a.astype(np.uint8)).convert("RGBA")
    res.putalpha(mask)
    return res


def main():
    gif = Image.open(os.path.join(HERE, "skeleton_original.gif"))
    cuts = []
    for i in range(FRAMES):
        gif.seek(i * gif.n_frames // FRAMES)
        cuts.append(cut(gif.convert("RGB")))
    b = [c.getbbox() for c in cuts]
    box = (min(x[0] for x in b), min(x[1] for x in b), max(x[2] for x in b), max(x[3] for x in b))
    for i, c in enumerate(cuts):
        c.crop(box).save(os.path.join(OUT, f"skeleton_{i}.png"))
    pile = Image.open(os.path.join(HERE, "skeleton_pile_original.webp")).convert("RGBA")
    pile = pile.crop(pile.getbbox())
    pile = finish(pile, (PILE_WIDE, round(pile.height * PILE_WIDE / pile.width)))
    pile.save(os.path.join(OUT, "skeleton_pile.png"))
    print(box, pile.size)


if __name__ == "__main__":
    main()
