"""v5.42: the Melon Cannon from Bubba's own drawing (melon_cannon_original.webp) and its sprite sheet
(melon_cannon_sprites_original.webp), and the four titans made with him. Those are put together from Bubba's drawings of both
halves until there is one of each:
  melon_cannon_body/_gun       him, his barrels apart so they can kick back into the vines (the gun is drawn first)
  melon_tank_1..3/_gun         the Jugger-nut (whole, cracked, more cracked) on his cart
  gatling_cannon_body/_gun     him with the Gatling Pea Turret's helmet and a fifth barrel
  chompomelon_body/_jaw/_lip   the Titan Chomper Maw in a melon's rind, same canvas and hinge; _gun is his barrels, on his back behind the jaw
  broad_cannon_body/_gun       the Brood-shroom riding his cart
melon_cannon.png, melon_tank.png and so on are all of them, for the packets.
Run: python tools/pvz15/gen_melon_cannon.py, then gen_modart.py (needs opencv-python and scipy)"""
import os
import cv2
import numpy as np
from PIL import Image
import gen_nut_titans as nt        # (these make their own pictures again too)

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
SCALE = 156 / 512                  # everything is put together at twice the drawing's size; he ends up 156 wide
K = 2 * 0.56                       # the sheet's parts are drawn bigger than on him

art = Image.open(os.path.join(HERE, "melon_cannon_original.webp")).convert("RGBA").crop((0, 16, 256, 240))
art = art.convert("RGBa").resize((512, 448), Image.LANCZOS).convert("RGBA")
sheet = Image.open(os.path.join(HERE, "melon_cannon_sprites_original.webp")).convert("RGBA")


def poly2(points):   # the drawing's pixels to the canvas
    return [(x * 2, (y - 16) * 2) for x, y in points]


GUN = poly2([(196.5, 46), (208, 41), (214, 42), (226, 56), (234, 70), (238, 70), (246, 77), (254.5, 95), (255.5, 111), (252, 126), (246.5, 127), (245, 149), (241, 157), (230, 159.5),
             (205, 160.5), (197, 159), (187, 151), (179.5, 139), (171.5, 121), (167.5, 100), (167, 86), (169.5, 70), (175.5, 59.5), (185, 55)])


def part(box, scale=1.0):
    p = sheet.crop(box)
    a = np.array(p)
    a[a[..., 3] < 40] = 0          # the sheet's faint smudges
    n, labels, stats, _ = cv2.connectedComponentsWithStats((a[..., 3] > 0).astype(np.uint8))
    a[labels != 1 + np.argmax(stats[1:, cv2.CC_STAT_AREA])] = 0
    return nt.resized(Image.fromarray(a, "RGBA"), p.width * K * scale, p.height * K * scale)


def erase(im, poly):
    a = np.array(im)
    m = nt.maw.mask(poly, im.size)
    a[..., 3] = np.where(m > 0, 0, a[..., 3])
    return Image.fromarray(a, "RGBA")


def finish(body, gun, name, stage=None):
    w = body.width * SCALE
    if stage is None or stage == 1:
        nt.save(gun, name + "_gun", w)
        whole = gun.copy()
        whole.alpha_composite(body)
        nt.save(whole, name, w)
    nt.save(body, name + ("_body" if stage is None else "_%d" % stage), w)


def canvas(w=512, h=448):
    return Image.new("RGBA", (w, h))


gun = nt.cut(art, GUN)
plank = part((520, 832, 884, 914))
wheel = part((520, 40, 640, 164))
vines = part((0, 383, 235, 692))
leaves = part((246, 540, 496, 778), 0.72)
barrel = part((692, 712, 860, 826))
VINES_AT = (202, 6)
loop = erase(vines, [(x * K, y * K) for x, y in [(0, 0), (94, 0), (92, 140), (104, 205), (134, 262), (164, 291), (240, 291), (240, 320), (0, 320)]])   # only the one by the barrels

# ---- the Melon Cannon
finish(erase(art, GUN), gun, "melon_cannon")

# ---- the Melon Tank
for i, n in enumerate(nt.nuts(), 1):
    body = canvas()
    nt.paste(body, plank, 78, 292)
    nt.paste(body, nt.resized(n, 346, 346 * nt.NUT_H / nt.NUT_W), 0, 30)
    nt.paste(body, loop, *VINES_AT)
    body = erase(body, GUN)
    nt.paste(body, plank.crop((0, 40, plank.width, plank.height)), 78, 332)
    nt.paste(body, wheel, 98, 296)
    nt.paste(body, wheel, 294, 296)
    finish(body, gun, "melon_tank", i)

# ---- the Gatling Cannon
fifth = canvas()
nt.paste(fifth, nt.resized(barrel, barrel.width * 1.0, barrel.height * 1.0).rotate(24, Image.BICUBIC, expand=True), 306, 0)
five = canvas()
five.alpha_composite(fifth)
five.alpha_composite(gun)
body = erase(art, GUN)
helmet = nt.part(nt.HELMET, 0.60)
nt.paste(body, helmet.rotate(14, Image.BICUBIC, expand=True), 62, 6)
finish(body, five, "gatling_cannon")

# ---- the Broad Cannon
brood = Image.open(os.path.join(HERE, "brood_shroom_original.webp")).convert("RGBA")
brood = brood.crop(brood.getchannel("A").point(lambda a: 255 if a > 20 else 0).getbbox())
brood = nt.resized(brood, 380, 380 * brood.height / brood.width)
body = canvas()
nt.paste(body, plank, 78, 292)
nt.paste(body, vines, *VINES_AT)
body = erase(body, GUN)
nt.paste(body, brood, 0, 306 - brood.height + 26)
nt.paste(body, wheel, 98, 296)
nt.paste(body, wheel, 294, 296)
finish(body, gun, "broad_cannon")

# ---- the Chompomelon
maw = nt.maw


def rind(a):
    """his purple skin as a melon's rind, with stripes; spots, teeth, lips and tongue stay as they are"""
    hsv = cv2.cvtColor(a[..., :3], cv2.COLOR_RGB2HSV).astype(np.float32)
    h, s, v = hsv[..., 0], hsv[..., 1], hsv[..., 2]
    skin = np.clip((h - 126) / 6, 0, 1) * np.clip((172 - h) / 5, 0, 1) * np.clip((s - 40) / 40, 0, 1)
    skin = cv2.GaussianBlur(skin, (0, 0), 1.0)[..., None]
    ys, xs = np.mgrid[0:a.shape[0], 0:a.shape[1]].astype(np.float32)
    wave = np.sin((ys + xs * 0.30 + 7 * np.sin(xs / 17)) / 11.5)          # along his jaws
    stripe = np.clip(wave * 2.2 - 0.5, 0, 1)
    green = np.dstack([57 - 24 * stripe, np.clip(s * 0.95 + 20, 0, 225), np.clip(v * (0.80 + 0.45 * stripe), 0, 235)]).astype(np.uint8)
    out = a.copy()
    out[..., :3] = (a[..., :3] * (1 - skin) + cv2.cvtColor(green, cv2.COLOR_HSV2RGB) * skin).astype(np.uint8)
    return out


body_im, jaw_im, lip_im = (Image.fromarray(rind(p), "RGBA") for p in (maw.body, maw.jaw_im, maw.lip_im))
small_gun = gun.crop(gun.getbbox())
f = 1.75
small_gun = nt.resized(small_gun, small_gun.width * f, small_gun.height * f).rotate(38, Image.BICUBIC, expand=True)
gun_im = Image.new("RGBA", maw.im.size)
nt.paste(gun_im, small_gun, 70, -18)
for im, name in ((body_im, "body"), (jaw_im, "jaw"), (lip_im, "lip"), (gun_im, "gun")):
    maw.small(np.array(im), "chompomelon_" + name)
whole = body_im.copy()
for im in (gun_im, jaw_im, lip_im):
    whole.alpha_composite(im)
maw.small(np.array(whole), "chompomelon")
print("maw canvas", maw.im.size)
