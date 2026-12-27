"""v5.38: the Peanut Titan and Chompizilla, put together from Bubba's own drawings until there is one of each:
  peanut_titan_1..3    the Jugger-nut (whole, cracked, more cracked) with the Gatling Pea Turret's helmet on
  peanut_titan_gun     the turret's barrels, for his right side (apart, so they can kick)
  chompizilla_1..3     the Jugger-nut's shell with the Titan Chomper Maw's lower jaw and throat in front
  chompizilla_jaw/_lip the Maw's upper jaw and lower lip in the shell's color, same canvas and hinge as the Maw's pictures
peanut_titan.png and chompizilla.png are all of them, for the packets.
Run: python tools/pvz15/gen_nut_titans.py, then gen_modart.py (needs opencv-python and scipy)"""
import os
import cv2
import numpy as np
from PIL import Image
import gen_jugger_nut as nut      # (these two make their own pictures again too)
import gen_titan_chomper as maw

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
NUT_W, NUT_H = nut.SIZE
SCALE = nut.WIDTH / NUT_W          # the Peanut Titan's nut is as big as the Jugger-nut


def cut(im, poly):
    """that part of a picture, with a soft edge"""
    a = np.array(im)
    m = cv2.GaussianBlur(maw.mask(poly, im.size).astype(np.float32) / 255, (0, 0), 0.8)
    a[..., 3] = (a[..., 3] * m).astype(np.uint8)
    return Image.fromarray(a, "RGBA")


def resized(im, w, h):
    return im.convert("RGBa").resize((round(w), round(h)), Image.LANCZOS).convert("RGBA")


def paste(canvas, im, x, y):
    layer = Image.new("RGBA", canvas.size)
    layer.paste(im, (round(x), round(y)))
    canvas.alpha_composite(layer)


def nuts():
    for x, y in nut.CORNERS:
        yield Image.fromarray(clean(np.array(nut.sheet.crop((x, y, x + NUT_W, y + NUT_H)))), "RGBA")


def clean(a):   # like gen_jugger_nut.py: the sheet's leftover lines go
    from scipy import ndimage
    solid = ndimage.binary_opening(a[..., 3] > 200, np.ones((9, 9)))
    labels, n = ndimage.label(solid)
    body = labels == 1 + np.argmax(ndimage.sum(solid, labels, range(1, n + 1)))
    a[~ndimage.binary_dilation(body, iterations=4)] = 0
    return a


# ---- the Peanut Titan
GUN = [(727, 330), (727, 262), (740, 215), (768, 178), (800, 155), (838, 153), (866, 172), (880, 200), (925, 205), (960, 250), (962, 330), (948, 400), (948, 480),
       (925, 536), (866, 540), (842, 568), (800, 566), (762, 548), (752, 500), (758, 444), (782, 424), (772, 392), (748, 394), (733, 372)]
HELMET = [(309, 235), (318, 185), (360, 140), (430, 106), (500, 100), (560, 113), (610, 146), (660, 186), (710, 203), (706, 228), (640, 243), (596, 256), (540, 279),
          (505, 304), (478, 304), (436, 292), (400, 285), (350, 281), (322, 262)]
GUN_SCALE, GUN_AT = 0.52, (394, 118)
HELMET_SCALE, HELMET_AT = 0.66, (92, 0)
SIZE = (530, NUT_H + 8)

turret = Image.open(os.path.join(HERE, "gatling_turret_original.webp")).convert("RGBA").crop((21, 131, 982, 971))


def part(poly, scale):
    p = cut(turret, poly).crop((min(x for x, _ in poly) - 3, min(y for _, y in poly) - 3, max(x for x, _ in poly) + 3, max(y for _, y in poly) + 3))
    return resized(p, p.width * scale, p.height * scale)


def save(im, name, width):
    resized(im, width, im.height * width / im.width).save(os.path.join(OUT, name + ".png"))


gun_im = Image.new("RGBA", SIZE)
gun = part(GUN, GUN_SCALE)
line = Image.new("RGBA", (gun.width + 8, gun.height + 8))
paste(line, gun, 4, 4)
a = cv2.GaussianBlur(cv2.dilate(np.array(line)[..., 3], np.ones((5, 5), np.uint8)), (0, 0), 0.8)   # an outline where he was cut off the turret
paste(gun_im, Image.fromarray(np.dstack([np.zeros(a.shape + (3,), np.uint8), a]), "RGBA"), GUN_AT[0] - 4, GUN_AT[1] - 4)
paste(gun_im, gun, *GUN_AT)
save(gun_im, "peanut_titan_gun", SIZE[0] * SCALE)
for i, n in enumerate(nuts(), 1):
    body = Image.new("RGBA", SIZE)
    paste(body, n, 0, 8)
    paste(body, part(HELMET, HELMET_SCALE), *HELMET_AT)
    save(body, "peanut_titan_%d" % i, SIZE[0] * SCALE)
    if i == 1:
        body.alpha_composite(gun_im)
        save(body, "peanut_titan", SIZE[0] * SCALE)

# ---- Chompizilla
MOUTH = [(296, 322), (330, 300), (420, 250), (600, 290), (700, 330), (742, 372), (800, 385), (897, 380), (897, 560), (870, 620), (800, 664), (700, 692), (560, 684), (440, 622), (356, 532), (312, 440)]
SHELL_SCALE, SHELL_AT = 1.5, (0, 92)


def shell_color(a):
    """his purple skin in the Jugger-nut's brown; spots, teeth, lips and tongue stay as they are"""
    hsv = cv2.cvtColor(a[..., :3], cv2.COLOR_RGB2HSV).astype(np.float32)
    h, s, v = hsv[..., 0], hsv[..., 1], hsv[..., 2]
    skin = np.clip((h - 126) / 6, 0, 1) * np.clip((153 - h) / 5, 0, 1) * np.clip((s - 40) / 40, 0, 1)
    skin = cv2.GaussianBlur(skin, (0, 0), 1.0)[..., None]
    brown = np.dstack([np.full_like(h, 21), np.clip(s * 0.95 + 25, 0, 205), np.clip(v * 0.92, 0, 255)]).astype(np.uint8)
    out = a.copy()
    out[..., :3] = (a[..., :3] * (1 - skin) + cv2.cvtColor(brown, cv2.COLOR_HSV2RGB) * skin).astype(np.uint8)
    return out


mouth = shell_color(maw.body)
mouth[..., 3] = np.minimum(mouth[..., 3], maw.mask(MOUTH, maw.im.size))
mouth_im = Image.fromarray(mouth, "RGBA")
jaw_im, lip_im = (Image.fromarray(shell_color(p), "RGBA") for p in (maw.jaw_im, maw.lip_im))
maw.small(np.array(jaw_im), "chompizilla_jaw")
maw.small(np.array(lip_im), "chompizilla_lip")
for i, n in enumerate(nuts(), 1):
    body = Image.new("RGBA", maw.im.size)
    paste(body, resized(n, NUT_W * SHELL_SCALE, NUT_H * SHELL_SCALE), *SHELL_AT)
    body.alpha_composite(mouth_im)
    maw.small(np.array(body), "chompizilla_%d" % i)
    if i == 1:
        body.alpha_composite(jaw_im)
        body.alpha_composite(lip_im)
        maw.small(np.array(body), "chompizilla")
