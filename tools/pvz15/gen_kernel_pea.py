"""PvZ 1.5 (v5.85): the Kernel Pea's stand-in pictures, made from Bubba's own Gatling Pea Turret: the pea green turns corn yellow,
and his head and the peas in his belt get kernels. Run it after gen_titan_rigs.py (same pieces in the same places), then gen_modart.py.

    python3 tools/pvz15/gen_kernel_pea.py
"""
import colorsys
import os

import numpy as np
from PIL import Image

ART = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "mod-art")


def hsv(a):
    rgb = a[..., :3] / 255.0
    hi, lo = rgb.max(-1), rgb.min(-1)
    d = np.where(hi > lo, hi - lo, 1)
    r, g, b = rgb[..., 0], rgb[..., 1], rgb[..., 2]
    h = np.where(hi == r, (g - b) / d % 6, np.where(hi == g, (b - r) / d + 2, (r - g) / d + 4)) * 60
    return np.where(hi > lo, h, 0), np.where(hi > 0, (hi - lo) / np.where(hi > 0, hi, 1), 0), hi


def corn(a, head, eye, stem):
    """head: box of his face. eye: a spot in it with a radius that stays smooth, since his blinking eyes go on top of it there. stem: boxes that stay green."""
    h, s, v = hsv(a)
    pea = np.clip((96 - h) / 10, 0, 1) * np.clip((h - 40) / 8, 0, 1) * np.clip((s - .25) / .15, 0, 1)   # his skin; the leaves are a greener green
    for x0, y0, x1, y1 in stem:
        pea[y0:y1, x0:x1] = 0
    # yellow, and orange where it's dark
    t = np.clip(v, 0, 1)
    yellow = np.stack([np.clip(t * 1.18 + .04, 0, 1), np.clip(t ** 1.08 * 1.0, 0, 1), np.clip(t ** 2 * (.30 + .5 * np.clip(.6 - s, 0, 1)), 0, 1)], -1) * 255
    y, x = np.mgrid[0:a.shape[0], 0:a.shape[1]]
    x0, y0, x1, y1 = head
    w, hh = (x1 - x0) / 6.0, (y1 - y0) / 7.0
    row = np.floor((y - y0) / hh)
    u = ((x - x0) / w + row % 2 * .5) % 1 - .5
    k = ((y - y0) / hh) % 1 - .5
    edge = np.clip((np.maximum(np.abs(u), np.abs(k)) - .33) / .17, 0, 1)
    shine = np.clip(1 - np.hypot(u + .14, k + .16) / .2, 0, 1)
    inside = ((x >= x0) & (x < x1) & (y >= y0) & (y < y1)) * np.clip((np.hypot(x - eye[0], y - eye[1]) - eye[2]) / (eye[2] * .35), 0, 1)
    yellow *= (1 - .30 * edge * inside)[..., None] * np.array([1, 1, 1]) - (edge * inside)[..., None] * np.array([0, .10, .05])
    yellow = yellow + (255 - yellow) * (.45 * shine * inside)[..., None]
    out = a.astype(float).copy()
    out[..., :3] = a[..., :3] * (1 - pea[..., None]) + np.clip(yellow, 0, 255) * pea[..., None]
    return Image.fromarray(out.round().astype(np.uint8), "RGBA")


for name, new, head, eye, stem in (("rig_gatling_turret", "rig_kernel_pea", (3, 2, 110, 102), (72, 62, 25), [(254, 0, 332, 96)]),
                             ("gatling_turret", "kernel_pea", (48, 18, 104, 62), (81, 45, 8), [(0, 56, 50, 122), (0, 76, 140, 122)])):
    a = np.array(Image.open(os.path.join(ART, name + ".png")).convert("RGBA"))
    corn(a, head, eye, stem).save(os.path.join(ART, new + ".png"))
