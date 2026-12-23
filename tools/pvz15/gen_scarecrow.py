"""v4.61: Bubba's Scarecrow Zombie, Zombie Crow and scarecrow, cut out for mod-art/:
scarecrow_zombie_0..11, crow_stand / crow_peck, crow_fly_0..3 (put together from the crow's own body and spread wing, since the
picture never flies) and scarecrow_tile (without the gravestone).
Run: python tools/pvz15/gen_scarecrow.py, then gen_modart.py"""
import os
import numpy as np
from PIL import Image, ImageDraw, ImageFilter
from gen_pult_shroom import finish, grow, pieces
from gen_skeleton import cut

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
FRAMES = 12
CROW = 0.62                      # the crow's picture is as big as a zombie's: small enough for six around him
TILE_HIGH = 118


def frame(picture, i):
    picture.seek(i)
    return picture.convert("RGB").copy()


def cut_zombie(im):
    """like gen_skeleton's cut, but his overalls are green too: only what has hardly any red in it is grass"""
    soft = np.asarray(im.filter(ImageFilter.GaussianBlur(0.8))).astype(int)
    r, g, b = soft[..., 0], soft[..., 1], soft[..., 2]
    grass = (g > r * 1.95) & (g > b * 1.3) & (g > 24) | (g > np.maximum(r, b) + 45)
    him = ~grass
    him[:3] = him[-3:] = False
    him[:, :2] = him[:, -2:] = False
    body = np.zeros_like(him)
    for y, x in max(pieces(him), key=len):
        body[y, x] = True
    body = ~grow(~grow(body, 1), 1)
    for hole in pieces(~body):
        if len(hole) < 30:
            for y, x in hole:
                body[y, x] = True
    mask = Image.fromarray((body * 255).astype(np.uint8)).filter(ImageFilter.MedianFilter(5))
    a = np.asarray(Image.blend(im, im.filter(ImageFilter.GaussianBlur(0.8)), 0.6)).astype(int).copy()
    a[..., 1] = np.minimum(a[..., 1], a[..., 0] * 3 // 2 + 8)   # no grass light on his edge
    res = Image.fromarray(a.astype(np.uint8)).convert("RGBA")
    res.putalpha(mask)
    return res


def zombie():
    gif = Image.open(os.path.join(HERE, "scarecrow_zombie_original.gif"))
    cuts = [cut_zombie(frame(gif, i * gif.n_frames // FRAMES)) for i in range(FRAMES)]
    b = [c.getbbox() for c in cuts]
    box = (min(x[0] for x in b), min(x[1] for x in b), max(x[2] for x in b), max(x[3] for x in b))
    for i, c in enumerate(cuts):
        c.crop(box).save(os.path.join(OUT, f"scarecrow_zombie_{i}.png"))
    print("zombie", box)


def masked(im, points, keep=True):
    """only what is inside the points (or only what is outside)"""
    m = Image.new("L", im.size, 0 if keep else 255)
    ImageDraw.Draw(m).polygon(points, fill=255 if keep else 0)
    res = im.copy()
    res.putalpha(Image.fromarray(np.minimum(np.asarray(im.getchannel("A")), np.asarray(m))))
    return res


def shrink(im, scale=CROW):
    return finish(im, (round(im.width * scale), round(im.height * scale)))


def crow():
    pic = Image.open(os.path.join(HERE, "zombie_crow_original.webp"))
    stand, preen = cut(frame(pic, 60)), cut(frame(pic, 0))
    big = Image.new("RGBA", (240, 240))
    big.paste(stand, (20, 20))
    hip = (122, 162)
    shrink(big.crop((60, 80, 180, 180))).save(os.path.join(OUT, "crow_stand.png"))
    shrink(big.rotate(26, Image.BICUBIC, center=hip).crop((60, 80, 180, 180))).save(os.path.join(OUT, "crow_peck.png"))

    # flying: no legs, body level, the wing he spreads while preening on his shoulder
    body = masked(big, [(85, 158), (122, 153), (130, 160), (128, 185), (85, 185)], False)
    shoulder = (112, 122)
    body = body.rotate(24, Image.BICUBIC, center=shoulder)
    wing = Image.new("RGBA", (240, 240))
    wing.paste(preen, (20, 20))
    wing = masked(wing, [(40, 100), (78, 116), (92, 121), (92, 136), (86, 162), (40, 150)])
    wide = wing.resize((312, 312), Image.BICUBIC)     # a crow's wings are longer than that
    root = (90, 128)
    wing = wide.crop((round(root[0] * 0.3), round(root[1] * 0.3), round(root[0] * 0.3) + 240, round(root[1] * 0.3) + 240))
    for i, turn in enumerate((-95, -135, 85, -135)):
        w = wing.rotate(turn, Image.BICUBIC, center=root)
        res = Image.new("RGBA", (240, 240))
        res.alpha_composite(body)
        layer = Image.new("RGBA", (240, 240))
        layer.paste(w, (shoulder[0] - root[0] + 22, shoulder[1] - root[1]))
        res.alpha_composite(layer)
        shrink(res.crop((40, 40, 200, 200))).save(os.path.join(OUT, f"crow_fly_{i}.png"))


def tile():
    im = Image.open(os.path.join(HERE, "scarecrow_original.webp")).convert("RGB")
    s = 3
    inside = [(p[0] / s, p[1] / s) for p in [
        (362, 6), (380, 14), (366, 118), (372, 134), (358, 160), (344, 166), (340, 240), (346, 250), (396, 244), (416, 262), (446, 262), (470, 284),
        (462, 300), (430, 318), (400, 314), (386, 320), (356, 312), (354, 352), (334, 390), (360, 412), (338, 440), (328, 440), (326, 520), (352, 536),
        (352, 556), (270, 558), (268, 530), (300, 520), (300, 460), (280, 460), (252, 416), (274, 394), (248, 352), (232, 340), (228, 306),
        (196, 304), (170, 280), (142, 266), (160, 238), (190, 238), (232, 244), (216, 226), (190, 210), (188, 176), (194, 130), (222, 96), (238, 76), (270, 66), (330, 20)]]
    m = Image.new("L", im.size, 0)
    ImageDraw.Draw(m).polygon(inside, fill=255)
    inside = np.asarray(m) > 0
    a = np.asarray(im).astype(int)
    r, g, b = a[..., 0], a[..., 1], a[..., 2]
    night = (b > g + 9) & (r > 38) & (b + 24 > r)     # the purple ground
    keep = inside.copy()
    while True:                                       # eaten away from the outside in, up to his black outline
        out = grow(~keep) & keep & night
        if not out.any():
            break
        keep &= ~out
    mask = Image.fromarray((keep * 255).astype(np.uint8)).filter(ImageFilter.MedianFilter(3))
    res = im.convert("RGBA")
    res.putalpha(mask)
    res = res.crop(res.getbbox())
    res = finish(res, (round(res.width * TILE_HIGH / res.height), TILE_HIGH))
    res.save(os.path.join(OUT, "scarecrow_tile.png"))
    print("tile", res.size)


if __name__ == "__main__":
    zombie()
    crow()
    tile()
