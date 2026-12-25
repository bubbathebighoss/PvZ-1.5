"""v5.28: Jugger-nut from Bubba's own sheet, tools/pvz15/jugger_nut_original.webp: whole at the bottom right, cracked at the
top left, more cracked at the bottom left. The faint lines and dots around them (left over from the sheet) are cut away.
All three get the same canvas, so he doesn't jump when he cracks: jugger_nut_1.png (whole) to _3.png.
Run: python tools/pvz15/gen_jugger_nut.py, then gen_modart.py (needs numpy and scipy)"""
import os
import numpy as np
from PIL import Image
from scipy import ndimage

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
WIDTH = 156
SIZE = (456, 396)
CORNERS = [(475, 600), (5, 190), (5, 600)]   # whole, cracked, more cracked

sheet = Image.open(os.path.join(HERE, "jugger_nut_original.webp")).convert("RGBA")
for i, (x, y) in enumerate(CORNERS, 1):
    a = np.array(sheet.crop((x, y, x + SIZE[0], y + SIZE[1])))
    solid = ndimage.binary_opening(a[..., 3] > 200, np.ones((9, 9)))   # thin lines go
    labels, n = ndimage.label(solid)
    body = labels == 1 + np.argmax(ndimage.sum(solid, labels, range(1, n + 1)))
    a[~ndimage.binary_dilation(body, iterations=4)] = 0
    ys, xs = np.nonzero(a[..., 3] > 60)
    print(i, xs.min(), xs.max(), ys.min(), ys.max())
    f = a.astype(np.float32)
    f[..., :3] *= f[..., 3:] / 255   # premultiplied, so no dark or light edge when it shrinks
    size = (WIDTH, round(SIZE[1] * WIDTH / SIZE[0]))
    s = np.stack([np.array(Image.fromarray(f[..., c]).resize(size, Image.LANCZOS)) for c in range(4)], -1)
    s[..., :3] /= np.maximum(s[..., 3:], 1) / 255
    Image.fromarray(np.clip(s, 0, 255).astype(np.uint8)).save(os.path.join(OUT, "jugger_nut_%d.png" % i))
