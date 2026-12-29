"""v5.94: the Kernel Nut and the Kernel Maw, stand-ins put together from Bubba's own drawings until Bubba draws them:
  kernel_nut_1..3            the Jugger-nut (whole, cracked, more cracked) in corn yellow with kernels, and Bubba's butter on his head
  kernel_maw_body/_jaw/_lip  the Titan Chomper Maw in corn yellow, same canvas and hinge
  kernel_maw_gun             his cobs, behind the jaw
kernel_nut.png and kernel_maw.png are all of them, for the packets.
Run: python tools/pvz15/gen_kernel_titans.py, then gen_modart.py (needs opencv-python and scipy)"""
import os
import cv2
import numpy as np
from PIL import Image, ImageDraw
import gen_nut_titans as nt        # (these make their own pictures again too)

ART = nt.OUT
maw = nt.maw
butter = Image.open(os.path.join(ART, "butter.png")).convert("RGBA")
butter = butter.crop(butter.getbbox())


def kernels(shape, w, h, x0=0, y0=0):
    """rows of kernels: how dark the lines between them are, and where they shine"""
    y, x = np.mgrid[0:shape[0], 0:shape[1]].astype(np.float32)
    row = np.floor((y - y0) / h)
    u = ((x - x0) / w + row % 2 * .5) % 1 - .5
    k = ((y - y0) / h) % 1 - .5
    return np.clip(((np.abs(u) ** 3.2 + np.abs(k) ** 3.2) ** (1 / 3.2) - .38) / .14, 0, 1), np.clip(1 - np.hypot(u + .15, k + .17) / .22, 0, 1)


def corn(a, mask, w, h, bright=1.25):
    """the masked part in corn yellow, keeping its light and dark, with kernels on it"""
    v = np.clip(a[..., :3].max(-1) / 255.0 * bright, 0, 1)
    yellow = np.stack([np.clip(v * 1.08 + .03, 0, 1), np.clip(v ** 1.12 * .92, 0, 1), np.clip(v ** 2 * .26, 0, 1)], -1)
    edge, shine = kernels(a.shape, w, h)
    lit = np.clip((v - .35) / .3, 0, 1)
    yellow *= 1 - (.42 * edge * lit)[..., None] * np.array([.7, 1, 1])
    yellow += (1 - yellow) * (.45 * shine * lit)[..., None]
    m = cv2.GaussianBlur(mask.astype(np.float32), (0, 0), 1.0)[..., None]
    out = a.copy()
    out[..., :3] = (a[..., :3] * (1 - m) + np.clip(yellow, 0, 1) * 255 * m).astype(np.uint8)
    return out


# ---- the Kernel Nut
UP = 70
b = nt.resized(butter, nt.NUT_W * .42, nt.NUT_W * .30)
for i, n in enumerate(nt.nuts(), 1):
    a = np.array(n)
    hsv = cv2.cvtColor(a[..., :3], cv2.COLOR_RGB2HSV).astype(np.float32)
    shell = np.clip((36 - hsv[..., 0]) / 4, 0, 1) * np.clip((hsv[..., 1] - 60) / 40, 0, 1) * np.clip((hsv[..., 2] - 40) / 40, 0, 1)
    im = Image.new("RGBA", (nt.NUT_W, nt.NUT_H + UP))
    nt.paste(im, Image.fromarray(corn(a, shell, 30, 25), "RGBA"), 0, UP)
    nt.paste(im, b, nt.NUT_W * .29, UP - b.height * .52)
    nt.save(im, "kernel_nut_%d" % i, nt.nut.WIDTH)
    if i == 1:
        nt.save(im, "kernel_nut", nt.nut.WIDTH)


# ---- the Kernel Maw
def skin(p):
    hsv = cv2.cvtColor(p[..., :3], cv2.COLOR_RGB2HSV).astype(np.float32)
    h, s = hsv[..., 0], hsv[..., 1]
    return np.clip((h - 126) / 6, 0, 1) * np.clip((172 - h) / 5, 0, 1) * np.clip((s - 40) / 40, 0, 1)


body_im, jaw_im, lip_im = (Image.fromarray(corn(p, skin(p), 44, 36, 1.45), "RGBA") for p in (maw.body, maw.jaw_im, maw.lip_im))


def cob(length, wide):
    """the Cob Cannon's cob, drawn: a rounded ear with kernels and two husk leaves"""
    im = Image.new("RGBA", (wide + 60, length + 40))
    d = ImageDraw.Draw(im)
    d.rounded_rectangle((26, 6, wide + 34, length), wide // 2, fill=(20, 14, 0, 255))
    d.rounded_rectangle((33, 13, wide + 27, length - 7), wide // 2 - 6, fill=(225, 225, 225, 255))
    a = np.array(im)
    x = np.mgrid[0:a.shape[0], 0:a.shape[1]][1]
    round_ = 1 - .45 * np.abs((x - (wide / 2 + 30)) / (wide / 2)) ** 2
    ear = a[..., 0] > 200
    a[..., :3] = np.where(ear[..., None], (a[..., :3] * np.clip(round_, .3, 1)[..., None]).astype(np.uint8), a[..., :3])
    im = Image.fromarray(corn(a, ear, 25, 21, 1.12), "RGBA")
    d = ImageDraw.Draw(im)
    for side in (-1, 1):
        c = wide / 2 + 30
        leaf = [(c, length + 34), (c + side * wide * .75, length * .72), (c + side * wide * .58, length * .38), (c + side * wide * .3, length * .72)]
        d.polygon(leaf, fill=(86, 158, 40, 255))
        d.line(leaf + [leaf[0]], fill=(20, 45, 8, 255), width=7, joint="curve")
    return im


gun_im = Image.new("RGBA", maw.im.size)
for x, y, turn, length, wide in ((215, 175, 24, 270, 96), (395, 115, -14, 270, 96), (300, 135, 4, 320, 112)):
    c = cob(length, wide).rotate(turn, Image.BICUBIC, expand=True)
    nt.paste(gun_im, c, x - c.width / 2, y - c.height / 2 + 40)
for im, name in ((body_im, "body"), (jaw_im, "jaw"), (lip_im, "lip"), (gun_im, "gun")):
    maw.small(np.array(im), "kernel_maw_" + name)
whole = body_im.copy()
for im in (gun_im, jaw_im, lip_im):
    whole.alpha_composite(im)
maw.small(np.array(whole), "kernel_maw")

if os.environ.get("PREVIEW"):
    names = ["jugger_nut_1", "kernel_nut_1", "kernel_nut_2", "kernel_nut_3", "titan_chomper", "cabbage_maw", "kernel_maw", "kernel_pea"]
    p = Image.new("RGBA", (4 * 180, 2 * 160), (90, 150, 70, 255))
    for i, name in enumerate(names):
        im = Image.open(os.path.join(ART, name + ".png")).convert("RGBA")
        p.alpha_composite(im, (i % 4 * 180 + 10, i // 4 * 160 + 155 - im.height))
    p.resize((1440, 640), Image.LANCZOS).save(os.environ["PREVIEW"])
