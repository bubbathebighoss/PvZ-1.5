"""v5.83: the Cabbage Cannon from Bubba's own drawing (cabbage_cannon_original.webp) and its sprite sheet
(cabbage_cannon_sprites_original.webp), and the titans made with him, put together from Bubba's drawings of both halves until
there is one of each. All on one canvas, 156 wide, in three layers so the top can kick back between the two planks:
  cabbage_cart_back, cabbage_cart   the back plank; the front plank and the wheels (the same for everybody on the cart)
  cabbage_cannon_top                him
  cabbage_barrage_top               him with the Gatling Pea Turret's helmet and barrels
  cabbage_tank_top_1..3             the Jugger-nut (whole, cracked, more cracked) with his mouth full of cabbages
  brood_cannon_top                  the Brood-shroom, the same way
  salad_cannon_top                  him with the Melon Cannon's barrels
  cabbage_maw_body/_jaw/_lip/_gun   the Titan Chomper Maw as a cabbage, same canvas and hinge; _gun is a pile of cabbages behind the jaw
cabbage_cannon.png, cabbage_barrage.png and so on are all of them, for the packets. The Cabbage Pumpkin is gen_pumpkin_titans.py's.
Run: python tools/pvz15/gen_cabbage_cannon.py, then gen_modart.py (needs opencv-python and scipy)"""
import os
import cv2
import numpy as np
from PIL import Image
import gen_nut_titans as nt        # (these make their own pictures again too)

HERE = os.path.dirname(os.path.abspath(__file__))
ART = os.path.join(HERE, "..", "..", "mod-art")
UP = 130                            # room over the drawing for what the others put on top
W, H = 824, 616 + UP
WIDE = 156

art = Image.new("RGBA", (W, H))
art.paste(Image.open(os.path.join(HERE, "cabbage_cannon_original.webp")).convert("RGBA"), (0, UP))
a = np.array(art)
a[a[..., 3] < 40] = 0
art = Image.fromarray(a, "RGBA")
sheet = Image.open(os.path.join(HERE, "cabbage_cannon_sprites_original.webp")).convert("RGBA")


def poly(points):
    return [(x, y + UP) for x, y in points]


def canvas():
    return Image.new("RGBA", (W, H))


def piece(box, scale=1.0):   # one thing off the sheet
    p = sheet.crop(box)
    p = p.crop(p.getchannel("A").point(lambda v: 255 if v > 60 else 0).getbbox())
    return nt.resized(p, p.width * scale, p.height * scale)


def paste(im, what, x, y, turn=0.0):   # by its middle
    if turn:
        what = what.rotate(turn, Image.BICUBIC, expand=True)
    nt.paste(im, what, x - what.width / 2, y + UP - what.height / 2)


def drawing(name, width):   # one of Bubba's other titans
    p = Image.open(os.path.join(HERE, name)).convert("RGBA")
    p = p.crop(p.getchannel("A").point(lambda v: 255 if v > 20 else 0).getbbox())
    return nt.resized(p, width, width * p.height / p.width)


# ---- the cart
PLANK = [(40, 398), (764, 385), (780, 400), (748, 540), (330, 545), (50, 545)]
cart = nt.cut(art, poly([(40, 402), (130, 402), (170, 404), (340, 399), (480, 402), (560, 396), (764, 390), (775, 400), (748, 540), (700, 545), (690, 616), (90, 616), (90, 545), (50, 545)]))
c = np.array(cart)   # his leaves' tips lie on the plank
c[(cv2.cvtColor(c[..., :3], cv2.COLOR_RGB2HSV)[..., 0] > 28) & (np.mgrid[0:H, 0:W][0] < UP + 408)] = 0
cart = Image.fromarray(c, "RGBA")
back = canvas()
paste(back, piece((534, 232, 888, 312), 1.02), 630, 336)

# ---- him: everything over the front plank, without the back plank
TOP = [(0, 90), (440, 0), (510, 0), (505, 80), (640, 70), (650, 180), (680, 190), (672, 285), (716, 280), (722, 352), (694, 372), (706, 412), (400, 430), (0, 430)]
top = nt.cut(art, poly(TOP))
t = np.array(top)   # the bits of the back plank between his leaf and his shell are brown
hsv = cv2.cvtColor(t[..., :3], cv2.COLOR_RGB2HSV)
ys, xs = np.mgrid[0:H, 0:W]
brown = (hsv[..., 0] < 27) & (hsv[..., 1] > 60) & (xs > 640) & (ys > UP + 250)
t[brown] = 0
top = Image.fromarray(t, "RGBA")
# his mouth: the cabbages in it, the leaf in front of them and the lower shell
MOUTH = poly([(312, 230), (350, 205), (346, 168), (384, 142), (396, 122), (440, 116), (480, 122), (530, 100), (600, 72), (622, 130), (622, 196), (640, 186), (676, 192), (668, 280), (640, 400),
              (330, 402), (345, 378), (326, 352), (330, 318), (304, 296), (318, 262)])
mouth = nt.cut(art, MOUTH)
front = nt.cut(art, poly([(300, 292), (440, 262), (472, 226), (492, 270), (496, 325), (520, 335), (560, 306), (606, 300), (628, 240), (634, 188), (676, 188), (670, 280), (640, 408), (320, 408), (345, 378), (326, 352), (330, 318)]))


def finish(name, im, stage=None):
    n = name + "_top" + ("" if stage is None else "_%d" % stage)
    nt.save(im, n, WIDE)
    if stage in (None, 1):
        whole = back.copy()
        whole.alpha_composite(im)
        whole.alpha_composite(cart)
        whole = nt.resized(whole, WIDE, H * WIDE / W)
        whole.crop(whole.getbbox()).save(os.path.join(ART, name + ".png"))


nt.save(back, "cabbage_cart_back", WIDE)
nt.save(cart, "cabbage_cart", WIDE)
finish("cabbage_cannon", top)

# ---- the Cabbage Barrage
im = canvas()
barrels = nt.part(nt.GUN, 0.86)
b = canvas()
paste(b, barrels, 596, 190)
im.alpha_composite(top)
im.alpha_composite(b)
im.alpha_composite(front)
paste(im, nt.part(nt.HELMET, 0.86), 292, 118, 16)
finish("cabbage_barrage", im)

# ---- the Cabbage Tank
leaves = [piece((640, 138, 728, 230)), piece((730, 138, 822, 230)), piece((415, 142, 522, 230)), piece((526, 142, 630, 230))]
for i, n in enumerate(nt.nuts(), 1):
    im = canvas()
    paste(im, leaves[2], 70, 350)
    paste(im, leaves[1], 690, 330)
    paste(im, nt.resized(n, 560, 560 * nt.NUT_H / nt.NUT_W), 318, 215)
    im.alpha_composite(mouth, (0, 0))
    finish("cabbage_tank", im, i)

# ---- the Brood Cannon
brood = drawing("brood_shroom_original.webp", 640)
im = canvas()
paste(im, leaves[2], 112, 366)
paste(im, leaves[1], 690, 330)
paste(im, brood, 330, 420 - brood.height / 2)
im.alpha_composite(mouth)
finish("brood_cannon", im)

# ---- the Salad Cannon: the Melon Cannon's barrels come out between the cabbages
melon = Image.open(os.path.join(HERE, "melon_cannon_original.webp")).convert("RGBA")
GUN = [(196.5, 46), (208, 41), (214, 42), (226, 56), (234, 70), (238, 70), (246, 77), (254.5, 95), (255.5, 111), (252, 126), (246.5, 127), (245, 149), (241, 157), (230, 159.5),
       (205, 160.5), (197, 159), (187, 151), (179.5, 139), (171.5, 121), (167.5, 100), (167, 86), (169.5, 70), (175.5, 59.5), (185, 55)]   # gen_melon_cannon.py's
gun = nt.cut(melon, GUN)
gun = gun.crop(gun.getbbox())
gun = nt.resized(gun, gun.width * 2.5, gun.height * 2.5)
im = canvas()
im.alpha_composite(top)
g = canvas()
paste(g, gun, 590, 160)
im.alpha_composite(g)
im.alpha_composite(front)
finish("salad_cannon", im)

# ---- the Cabbage Maw
maw = nt.maw


def leafy(p):
    """his purple skin in the cabbage's green; spots, teeth, lips and tongue stay as they are"""
    hsv = cv2.cvtColor(p[..., :3], cv2.COLOR_RGB2HSV).astype(np.float32)
    h, s, v = hsv[..., 0], hsv[..., 1], hsv[..., 2]
    skin = np.clip((h - 126) / 6, 0, 1) * np.clip((172 - h) / 5, 0, 1) * np.clip((s - 40) / 40, 0, 1)
    skin = cv2.GaussianBlur(skin, (0, 0), 1.0)[..., None]
    green = np.dstack([np.full_like(h, 41), np.clip(s * 0.95 + 15, 0, 215), np.clip(v * 1.28, 0, 248)]).astype(np.uint8)
    out = p.copy()
    out[..., :3] = (p[..., :3] * (1 - skin) + cv2.cvtColor(green, cv2.COLOR_HSV2RGB) * skin).astype(np.uint8)
    return out


body_im, jaw_im, lip_im = (Image.fromarray(leafy(p), "RGBA") for p in (maw.body, maw.jaw_im, maw.lip_im))
big = piece((834, 152, 912, 230), 2.0)
gun_im = Image.new("RGBA", maw.im.size)
leaf = piece((890, 390, 984, 496), 1.9)
for im, x, y, turn in ((leaf, 200, 190, 40), (leaf, 330, 90, -8), (big, 250, 225, 0), (big, 372, 205, 10), (big, 300, 120, -8), (big, 195, 315, 14), (big, 318, 290, 0)):
    im = im.rotate(turn, Image.BICUBIC, expand=True)
    nt.paste(gun_im, im, x - im.width / 2, y - im.height / 2)
for im, name in ((body_im, "body"), (jaw_im, "jaw"), (lip_im, "lip"), (gun_im, "gun")):
    maw.small(np.array(im), "cabbage_maw_" + name)
whole = body_im.copy()
for im in (gun_im, jaw_im, lip_im):
    whole.alpha_composite(im)
maw.small(np.array(whole), "cabbage_maw")

if os.environ.get("PREVIEW"):
    names = ["cabbage_cannon", "cabbage_barrage", "cabbage_tank", "brood_cannon", "salad_cannon", "cabbage_maw", "cabbage_cannon_top", "cabbage_cart"]
    p = Image.new("RGBA", (4 * 180, 2 * 160), (90, 150, 70, 255))
    for i, name in enumerate(names):
        im = Image.open(os.path.join(ART, name + ".png"))
        p.alpha_composite(im, (i % 4 * 180 + 10, i // 4 * 160 + 155 - im.height))
    p.resize((1440, 640), Image.LANCZOS).save(os.environ["PREVIEW"])
