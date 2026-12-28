"""v4.93: the Mortar Zapper-pult from Bubba's own drawing, tools/pvz15/mortar_zapper_original.png, with the white around him cut away:
mod-art/mortar_zapper.png, mortar_zapper_shoot_0.png (ducking before a shot) and mortar_zapper_shoot_1.png (stretched after it).
Prints where the hole in his cap and the top of his Zaptail's antenna are, counted from the plant's top left corner (MortarZapper.cpp).
Run: python tools/pvz15/gen_mortar_zapper.py, then gen_modart.py"""
import os
from collections import deque
import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
TALL = 84                           # how tall he is on the lawn, antenna and all
HOLE, TIP = (156, 74), (46, 14)     # in Bubba's drawing

rgb = np.asarray(Image.open(os.path.join(HERE, "mortar_zapper_original.png")).convert("RGB")).astype(float)
h, w = rgb.shape[:2]
low = rgb.min(axis=2)

# the paper: white joined to the edge of the picture, and the white shut in by the antenna's coil
paper = np.zeros((h, w), bool)
todo = deque((y, x) for y in range(h) for x in range(w) if y in (0, h - 1) or x in (0, w - 1) or (low[y, x] > 235 and y < 50 and x < 70))
while todo:
    y, x = todo.popleft()
    if paper[y, x] or low[y, x] <= 235:
        continue
    paper[y, x] = True
    for ny, nx in ((y + 1, x), (y - 1, x), (y, x + 1), (y, x - 1)):
        if 0 <= ny < h and 0 <= nx < w and not paper[ny, nx]:
            todo.append((ny, nx))

# the pixels next to the paper are his outline mixed with white: take the white back out
alpha = np.where(paper, 0.0, 1.0)
near = paper.copy()
for _ in range(2):
    grown = near.copy()
    grown[1:] |= near[:-1]
    grown[:-1] |= near[1:]
    grown[:, 1:] |= near[:, :-1]
    grown[:, :-1] |= near[:, 1:]
    near = grown
edge = near & ~paper
alpha[edge] = np.clip((255.0 - low[edge]) / 150.0, 0.0, 1.0)
a = np.maximum(alpha, 0.02)[..., None]
color = np.where(edge[..., None], np.clip((rgb - 255.0 * (1.0 - a)) / a, 0, 255), rgb)
im = Image.fromarray(np.dstack([color, alpha * 255.0]).round().astype(np.uint8), "RGBA")

box = im.getchannel("A").point(lambda v: 255 if v > 20 else 0).getbbox()
im = im.crop(box).convert("RGBa")
scale = TALL / im.height
wide = round(im.width * scale)


def save(name, size):
    im.resize(size, Image.LANCZOS).convert("RGBA").save(os.path.join(OUT, name + ".png"))


save("mortar_zapper", (wide, TALL))
save("mortar_zapper_shoot_0", (round(wide * 1.06), round(TALL * 0.88)))
save("mortar_zapper_shoot_1", (round(wide * 0.95), round(TALL * 1.08)))
print("size", (wide, TALL), "cut", box)
for name, (x, y) in (("hole", HOLE), ("antenna", TIP)):   # MegaGatling_DrawPlantPicture: middle at 44, bottom at 84
    print(name, round(44 - wide / 2 + (x - box[0]) * scale, 1), round(84 - TALL + (y - box[1]) * scale, 1))
