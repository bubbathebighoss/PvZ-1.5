"""v5.86: the glove items. Move, Separate, Exchange, Take and Heal are Bubba's own drawings (gloves_original.jpg); the Deluxe Glove
(deluxe_glove_original.jpg), Shoot (v5.90, shoot_glove_original.jpg) and the Zombie Glove (v5.92, zombie_glove_original.jpg) were made with AI by Bubba. The gray around each one is cut away up to its black outline.
Run: python tools/pvz15/gen_gloves.py, then gen_modart.py"""
import os
import numpy as np
from collections import deque
from PIL import Image, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
SIZE = 128
BOXES = {   # x0, y0, x1, y1 in gloves_original.jpg, the written labels left out
    "move": (20, 26, 274, 280), "separate": (298, 4, 518, 298), "exchange": (176, 272, 404, 518),
    "take": (28, 508, 264, 758), "heal": (322, 494, 542, 754),
}


def cut(img, name):
    a = np.array(img.convert("RGB")).astype(int)
    h, w = a.shape[:2]
    gray = (a.max(2) - a.min(2) < 24) & (a.mean(2) > 52) & (a.mean(2) < 130)
    out = np.zeros((h, w), bool)
    todo = deque([(y, x) for y in range(h) for x in (0, w - 1)] + [(y, x) for x in range(w) for y in (0, h - 1)])
    while todo:
        y, x = todo.popleft()
        if 0 <= y < h and 0 <= x < w and not out[y, x] and gray[y, x]:
            out[y, x] = True
            todo.extend(((y + 1, x), (y - 1, x), (y, x + 1), (y, x - 1)))
    # only the biggest piece left: no bits of a label
    left, seen, best = ~out, np.zeros((h, w), bool), []
    for sy, sx in zip(*np.nonzero(left)):
        if seen[sy, sx]:
            continue
        piece, todo = [], [(sy, sx)]
        seen[sy, sx] = True
        while todo:
            y, x = todo.pop()
            piece.append((y, x))
            for ny, nx in ((y + 1, x), (y - 1, x), (y, x + 1), (y, x - 1)):
                if 0 <= ny < h and 0 <= nx < w and left[ny, nx] and not seen[ny, nx]:
                    seen[ny, nx] = True
                    todo.append((ny, nx))
        best = max(best, piece, key=len)
    alpha = np.zeros((h, w), np.uint8)
    ys, xs = np.array(best).T
    alpha[ys, xs] = 255
    rgba = Image.fromarray(np.dstack([a.astype(np.uint8), np.array(Image.fromarray(alpha).filter(ImageFilter.GaussianBlur(0.7)))]), "RGBA")
    rgba = rgba.crop((xs.min() - 1, ys.min() - 1, xs.max() + 2, ys.max() + 2))
    # the edge is outline: black, not the gray it was mixed with
    b = np.array(rgba)
    b[b[..., 3] < 250, :3] = b[b[..., 3] < 250, :3] // 4
    scale = SIZE / max(b.shape[:2])
    p = b.astype(np.float32)
    p[..., :3] *= p[..., 3:] / 255
    size = (round(b.shape[1] * scale), round(b.shape[0] * scale))
    p = np.dstack([np.array(Image.fromarray(p[..., i]).resize(size, Image.LANCZOS)) for i in range(4)])
    p[..., :3] *= 255 / np.maximum(p[..., 3:], 1)
    Image.fromarray(p.clip(0, 255).astype(np.uint8), "RGBA").save(os.path.join(HERE, "..", "..", "mod-art", "glove_" + name + ".png"))
    print("glove_" + name, size)


sheet = Image.open(os.path.join(HERE, "gloves_original.jpg"))
for name, box in BOXES.items():
    cut(sheet.crop(box), name)
cut(Image.open(os.path.join(HERE, "deluxe_glove_original.jpg")), "deluxe")
cut(Image.open(os.path.join(HERE, "shoot_glove_original.jpg")).resize((432, 576), Image.LANCZOS).transpose(Image.FLIP_LEFT_RIGHT), "shoot")   # turned to point right, at the zombies
cut(Image.open(os.path.join(HERE, "zombie_glove_original.jpg")).resize((432, 570), Image.LANCZOS), "zombie")

# what Shoot fires, flying right: a white-hot ball in pink light with a tail
W, H = 160, 64
y, x = np.mgrid[0:H, 0:W].astype(np.float32)
cx, cy = W - 34, H / 2 - 0.5
dx, dy = x - cx, y - cy
back = np.clip(-dx / cx, 0, 1)
tail = np.where(dx < 0, (1 - back) ** 1.2 * np.exp(-(dy / (4 + 13 * (1 - back))) ** 2), 0)
ball = np.exp(-(np.hypot(dx, dy) / 17) ** 4)
glow = np.exp(-(np.hypot(dx, dy) / 23) ** 2)
hot = np.clip(np.exp(-(np.hypot(dx, dy) / 10) ** 2) * 1.3 + tail ** 3 * 0.6, 0, 1)[..., None]
rgb = np.array([255, 32, 150]) * (1 - hot) + np.array([255, 245, 252]) * hot
alpha = np.clip(np.maximum(np.maximum(ball, glow * 0.8), tail * 0.9), 0, 1)
alpha *= np.clip(np.minimum(np.minimum(y, H - 1 - y), np.minimum(x, W - 1 - x)) / 5, 0, 1)
Image.fromarray(np.dstack([rgb, alpha * 255]).clip(0, 255).astype(np.uint8), "RGBA").save(os.path.join(HERE, "..", "..", "mod-art", "glove_shoot_ball.png"))
