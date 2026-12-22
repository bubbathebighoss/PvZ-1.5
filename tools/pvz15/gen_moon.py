"""PvZ 1.5 (v4.49): the Moon world's blood moon, drawn here (no picture from Bubba yet) -> mod-art/blood_moon.png

Usage (from the repo root):  python tools/pvz15/gen_moon.py && python tools/pvz15/gen_modart.py
"""
import os
import numpy as np
from PIL import Image, ImageDraw, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
rng = np.random.default_rng(15)


def noise(w, h, cell):
    small = rng.integers(0, 256, (h // cell + 2, w // cell + 2), dtype=np.uint8)
    im = Image.fromarray(small).resize(((w // cell + 2) * cell, (h // cell + 2) * cell), Image.BICUBIC)
    return np.asarray(im.crop((0, 0, w, h)), dtype=np.float32) / 255 - 0.5


def blood_moon():
    size, r, k = 240, 84, 3
    n = size * k
    yy, xx = np.mgrid[0:n, 0:n].astype(np.float32)
    dist = np.hypot(xx - n / 2, yy - n / 2) / k
    shade = np.clip(1.12 - .42 * dist / r - .10 * (xx - n / 2 + yy - n / 2) / (k * r), .45, 1.2) + noise(n, n, 90) * .18 + noise(n, n, 30) * .10
    rgb = np.clip(np.array([214, 46, 30], np.float32) * shade[..., None], 0, 255).astype(np.uint8)
    disc = Image.fromarray(rgb).convert("RGBA")
    spots = Image.new("RGBA", disc.size, (0, 0, 0, 0))
    d = ImageDraw.Draw(spots)
    for x, y, q in [(90, 90, 17), (140, 78, 10), (152, 124, 20), (104, 146, 13), (76, 124, 8), (126, 168, 9), (122, 108, 7)]:
        d.ellipse([v * k for v in (x - q, y - q * .92, x + q, y + q * .92)], fill=(110, 12, 14, 150))
        d.arc([v * k for v in (x - q, y - q * .92, x + q, y + q * .92)], 20, 160, fill=(255, 120, 90, 150), width=2 * k)
    disc.alpha_composite(spots.filter(ImageFilter.GaussianBlur(1.5 * k)))
    inside = np.clip((r - dist) * k + .5, 0, 1)
    halo = np.clip((size / 2 - dist) / (size / 2 - r), 0, 1) ** 2 * .62
    alpha = np.maximum(inside, halo)
    out = np.asarray(disc).copy()
    out[..., :3] = (out[..., :3] * inside[..., None] + np.array([255, 40, 24]) * (1 - inside[..., None])).astype(np.uint8)
    out[..., 3] = (alpha * 255).astype(np.uint8)
    Image.fromarray(out).convert("RGBa").resize((size, size), Image.LANCZOS).convert("RGBA").save(os.path.join(ROOT, "mod-art", "blood_moon.png"))


blood_moon()
