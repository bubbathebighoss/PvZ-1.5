"""v5.97: Brutter-shroom, Cabbage Kernel and Kernel Cannon, stand-ins put together from Bubba's own drawings until Bubba draws them:
  rig_brutter_shroom, brutter_shroom      the Brood-shroom in corn yellow (same pieces in the same places), brutter_butter goes on his cap
  cabbage_kernel_top, cabbage_kernel      the Cabbage Cannon with cobs and butter between his cabbages
  kernel_cannon_body, _gun, kernel_cannon the Melon Cannon in corn yellow, with butter for wheels
Run: python tools/pvz15/gen_kernel_titans_2.py, then gen_modart.py (needs opencv-python and scipy)"""
import os
import cv2
import numpy as np
from PIL import Image
import gen_cabbage_cannon as cc
import gen_kernel_titans as kt       # (these make their own pictures again too)

ART = kt.ART
nt = kt.nt
UP = 4                               # the small pictures are done 4x as big, so the kernels come out clean


def load(name):
    im = Image.open(os.path.join(ART, name + ".png")).convert("RGBA")
    return np.array(im.resize((im.width * UP, im.height * UP), Image.LANCZOS)), im.size


def save(a, size, name):
    Image.fromarray(a, "RGBA").resize(size, Image.LANCZOS).save(os.path.join(ART, name + ".png"))


def hsv(a):
    return [c.astype(np.float32) for c in cv2.split(cv2.cvtColor(a[..., :3], cv2.COLOR_RGB2HSV))]


# ---- the Brutter-shroom: everything purple turns corn yellow
def brutter(name, new):
    a, size = load(name)
    h, s, v = hsv(a)
    purple = np.clip((h - 126) / 6, 0, 1) * np.clip((172 - h) / 5, 0, 1) * np.clip((s - 22) / 30, 0, 1)
    out = kt.corn(a, purple, 34, 28, 1.75)
    if new.startswith("rig_"):
        save(out, size, new)
        return
    big = Image.fromarray(out, "RGBA")
    b = nt.resized(kt.butter, 52 * UP, 46 * UP)
    im = Image.new("RGBA", (big.width, big.height + 26 * UP))
    im.alpha_composite(big, (0, 26 * UP))
    im.alpha_composite(b, (int(big.width * .50 - b.width / 2), 0))
    save(np.array(im), (size[0], size[1] + 26), new)


brutter("rig_brood_shroom", "rig_brutter_shroom")
brutter("brood_shroom", "brutter_shroom")
nt.resized(kt.butter, 52, 46).save(os.path.join(ART, "brutter_butter.png"))

# ---- the Cabbage Kernel
im = cc.canvas()
im.alpha_composite(cc.top)
for x, y, turn, length, wide in ((505, 95, 14, 210, 84), (610, 125, -24, 200, 80)):
    cc.paste(im, kt.cob(length, wide), x, y, turn)
cc.paste(im, nt.resized(kt.butter, 180, 160), 440, 175, 6)
cc.paste(im, nt.resized(kt.butter, 150, 135), 585, 225, -8)
im.alpha_composite(cc.front)
cc.finish("cabbage_kernel", im)

# ---- the Kernel Cannon
parts = {}
for part in ("body", "gun"):
    a, size = load("melon_cannon_" + part)
    h, s, v = hsv(a)
    y, x = np.mgrid[0:a.shape[0], 0:a.shape[1]] / UP
    leaf = (x < 58) & (y > 58) & (h > 48)
    shell = np.clip((h - 22) / 6, 0, 1) * np.clip((80 - h) / 6, 0, 1) * np.clip((s - 60) / 40, 0, 1) * (~leaf) * (y < 96)
    a = kt.corn(a, shell, 30, 25, 1.35)
    red = ((h < 8) | (h > 168)) & (s > 60) & (y > 88)
    lum = np.clip(v / 255.0, 0, 1)[..., None]
    m = cv2.GaussianBlur(red.astype(np.float32), (0, 0), 1.5)[..., None]
    a[..., :3] = (a[..., :3] * (1 - m) + np.clip(lum * np.array([275, 262, 165]), 0, 255) * m).astype(np.uint8)
    parts[part] = a
    save(a, size, "kernel_cannon_" + part)
whole = Image.fromarray(parts["gun"], "RGBA")
whole.alpha_composite(Image.fromarray(parts["body"], "RGBA"))
save(np.array(whole), size, "kernel_cannon")

if os.environ.get("PREVIEW"):
    names = ["brutter_shroom", "cabbage_kernel", "kernel_cannon", "rig_brutter_shroom", "kernel_cannon_body", "kernel_cannon_gun"]
    p = Image.new("RGBA", (3 * 440, 2 * 400), (90, 150, 70, 255))
    for i, name in enumerate(names):
        im = Image.open(os.path.join(ART, name + ".png")).convert("RGBA")
        k = min(420 / im.width, 390 / im.height)
        p.alpha_composite(im.resize((int(im.width * k), int(im.height * k)), Image.LANCZOS), (i % 3 * 440 + 10, i // 3 * 400))
    p.save(os.environ["PREVIEW"])
