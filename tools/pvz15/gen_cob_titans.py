"""v5.83: the Cryo Cannon and the Pyro Cannon from Bubba's own drawings (cryo_cannon_original.webp, pyro_cannon_original.webp):
cropped to the plant and made small, 158 wide, the wheels at the bottom.
Run: python tools/pvz15/gen_cob_titans.py, then gen_modart.py"""
import os
import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
WIDE = 158

for name in ("cryo_cannon", "pyro_cannon"):
    a = np.array(Image.open(os.path.join(HERE, name + "_original.webp")).convert("RGBA")).astype(np.float32)
    ys, xs = np.nonzero(a[..., 3] > 20)
    a = a[ys.min():ys.max() + 1, xs.min():xs.max() + 1]
    a[..., :3] *= a[..., 3:] / 255   # or the clear pixels' color gets into the edge
    h = round(a.shape[0] * WIDE / a.shape[1])
    a = np.dstack([np.array(Image.fromarray(a[..., i]).resize((WIDE, h), Image.LANCZOS)) for i in range(4)])
    a[..., :3] *= 255 / np.maximum(a[..., 3:], 1)
    Image.fromarray(a.clip(0, 255).astype(np.uint8), "RGBA").save(os.path.join(HERE, "..", "..", "mod-art", name + ".png"))
    print(name, WIDE, h)
