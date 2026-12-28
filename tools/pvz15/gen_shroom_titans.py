"""v5.40: the Force-shroom and the Angler-shroom, put together from Bubba's own titan drawings until there is one of each:
  force_shroom_body   the Brood-shroom with the Gatling Pea Turret's helmet on his cap
  force_shroom_gun    the turret's barrels in purple, at his right side (apart, so they can kick)
  angler_shroom_body / _jaw / _lip   the Titan Chomper Maw with the Brood-shroom's cap on his upper jaw, and a glowing
                      light hanging in front of his mouth like an anglerfish's; the Maw's canvas with PAD more around it
force_shroom.png and angler_shroom.png are all of them, for the packets.
Run: python tools/pvz15/gen_shroom_titans.py, then gen_modart.py (needs opencv-python and scipy)"""
import os
import cv2
import numpy as np
from PIL import Image, ImageDraw, ImageFilter
import gen_nut_titans as nuts      # its helpers and the turret's outlines (these make their own pictures again too)
import gen_titan_chomper as maw

HERE = os.path.dirname(os.path.abspath(__file__))
brood = Image.open(os.path.join(HERE, "brood_shroom_original.webp")).convert("RGBA")
brood = brood.crop(brood.getchannel("A").point(lambda a: 255 if a > 20 else 0).getbbox())


def purple(im):
    """the turret's green in the Brood-shroom's purple"""
    a = np.array(im)
    hsv = cv2.cvtColor(a[..., :3], cv2.COLOR_RGB2HSV).astype(np.float32)
    h, s, v = hsv[..., 0], hsv[..., 1], hsv[..., 2]
    green = np.clip((h - 28) / 6, 0, 1) * np.clip((92 - h) / 6, 0, 1) * np.clip((s - 40) / 40, 0, 1)
    green = cv2.GaussianBlur(green, (0, 0), 1.0)[..., None]
    paint = np.dstack([np.full_like(h, 148), np.clip(s * 0.8, 0, 190), np.clip(v * 0.82, 0, 255)]).astype(np.uint8)
    a[..., :3] = (a[..., :3] * (1 - green) + cv2.cvtColor(paint, cv2.COLOR_HSV2RGB) * green).astype(np.uint8)
    return Image.fromarray(a, "RGBA")


# ---- the Force-shroom
FORCE_WIDTH = 158                       # the Brood-shroom's part, as wide as he is
TOP, RIGHT = 56, 0                     # room for the helmet and the barrels
GUN_SCALE, GUN_AT = 0.56, (455, 218)
HELMET_SCALE, HELMET_AT = 0.72, (186, 0)
size = (brood.width + RIGHT, brood.height + TOP)
body = Image.new("RGBA", size)
nuts.paste(body, brood, 0, TOP)
nuts.paste(body, nuts.part(nuts.HELMET, HELMET_SCALE), *HELMET_AT)
gun = purple(nuts.part(nuts.GUN, GUN_SCALE))
line = Image.new("RGBA", (gun.width + 8, gun.height + 8))
nuts.paste(line, gun, 4, 4)
edge = cv2.GaussianBlur(cv2.dilate(np.array(line)[..., 3], np.ones((5, 5), np.uint8)), (0, 0), 0.8)
gun_im = Image.new("RGBA", size)
nuts.paste(gun_im, Image.fromarray(np.dstack([np.zeros(edge.shape + (3,), np.uint8), edge]), "RGBA"), GUN_AT[0] - 4, GUN_AT[1] - 4)
nuts.paste(gun_im, gun, *GUN_AT)
force_wide = size[0] * FORCE_WIDTH / brood.width
nuts.save(body, "force_shroom_body", force_wide)
nuts.save(gun_im, "force_shroom_gun", force_wide)
body.alpha_composite(gun_im)
nuts.save(body, "force_shroom", force_wide)

# ---- the Angler-shroom
PAD_X, PAD_Y = 84, 100                  # in the Maw's pixels: left and right, and on top
CAP = [(0, 0), (600, 0), (600, 150), (565, 215), (500, 240), (476, 232), (466, 212), (440, 192), (412, 184), (376, 166), (340, 160), (300, 166), (262, 184),
       (236, 205), (214, 210), (180, 206), (150, 222), (132, 250), (128, 285), (122, 308), (0, 318)]
CAP_SCALE, CAP_AT = 1.12, (282, 6)
LURE_COLOR = (170, 255, 190)
canvas = (maw.im.width + 2 * PAD_X, maw.im.height + PAD_Y)


def padded(im):
    out = Image.new("RGBA", canvas)
    nuts.paste(out, im, PAD_X, PAD_Y)
    return out


cap = nuts.cut(brood, CAP)
cap = nuts.resized(cap, cap.width * CAP_SCALE, cap.height * CAP_SCALE)
jaw = Image.new("RGBA", canvas)
# the light: a stalk out of the front of his cap, and a ball that hangs in front of his teeth
BALL, BALL_R = (canvas[0] - 72, 400), 40
points = [(850, 110), (930, 20), (1015, 60), (BALL[0], BALL[1] - 30)]
curve = [tuple(sum(c * p[k] for c, p in zip(((1 - t) ** 3, 3 * t * (1 - t) ** 2, 3 * t * t * (1 - t), t ** 3), points)) for k in (0, 1)) for t in np.linspace(0, 1, 400)]
glow = Image.new("L", canvas, 0)
ImageDraw.Draw(glow).ellipse((BALL[0] - 52, BALL[1] - 52, BALL[0] + 52, BALL[1] + 52), fill=190)
glow = glow.filter(ImageFilter.GaussianBlur(14))
halo = Image.new("RGBA", canvas, LURE_COLOR + (0,))
halo.putalpha(glow)
jaw.alpha_composite(halo)
draw = ImageDraw.Draw(jaw)
for wide, color in ((26, (24, 8, 30, 255)), (13, (122, 52, 128, 255))):
    for x, y in curve:
        draw.ellipse((x - wide / 2, y - wide / 2, x + wide / 2, y + wide / 2), fill=color)
for r, color in ((BALL_R, (20, 60, 34, 255)), (BALL_R - 7, (110, 226, 140, 255)), (BALL_R - 16, (206, 255, 214, 255))):
    draw.ellipse((BALL[0] - r, BALL[1] - r, BALL[0] + r, BALL[1] + r), fill=color)
jaw.alpha_composite(padded(Image.fromarray(np.array(maw.jaw_im), "RGBA")))
nuts.paste(jaw, cap, *CAP_AT)

wide = maw.WIDE * canvas[0] / maw.im.width
pieces = {"angler_shroom_body": padded(Image.fromarray(maw.body, "RGBA")), "angler_shroom_jaw": jaw, "angler_shroom_lip": padded(Image.fromarray(np.array(maw.lip_im), "RGBA"))}
whole = Image.new("RGBA", canvas)
for name, im in pieces.items():
    whole.alpha_composite(im)
    nuts.save(im, name, wide)
nuts.save(whole, "angler_shroom", wide)
s = maw.WIDE / maw.im.width
print("angler hinge", (maw.HINGE[0] + PAD_X) * s, (maw.HINGE[1] + PAD_Y) * s, "pad", PAD_X * s, PAD_Y * s, "force", round(force_wide), "wide")

if os.environ.get("PREVIEW"):
    sheet = Image.new("RGB", (canvas[0] * 2, canvas[1] + size[1]), (90, 150, 60))
    sheet.paste(whole, (0, 0), whole)
    bite = pieces["angler_shroom_body"].copy()
    bite.alpha_composite(jaw.rotate(-24, Image.BICUBIC, center=(maw.HINGE[0] + PAD_X, maw.HINGE[1] + PAD_Y)))
    bite.alpha_composite(pieces["angler_shroom_lip"])
    sheet.paste(bite, (canvas[0], 0), bite)
    sheet.paste(body, (0, canvas[1]), body)
    sheet.save(os.environ["PREVIEW"])
