"""v4.92: Bubba's picture of the Lightning Reed powered up by lightning (Thunderstrike), scaled to line up with the
other Lightning Reed pictures: mod-art/lightning_reed_powered.png.
Run: python tools/pvz15/gen_lightning_reed_powered.py, then gen_modart.py"""
import os
import numpy as np
from PIL import Image
from gen_pult_shroom import finish

HERE = os.path.dirname(os.path.abspath(__file__))
SCALE = 0.15

px = np.array(Image.open(os.path.join(HERE, "lightning_reed_powered_original.webp")).convert("RGBA"))
px[px[..., 3] < 70] = 0      # faint dots around the leaves
im = Image.fromarray(px)
im = im.crop(im.getbbox())
finish(im, (round(im.width * SCALE), round(im.height * SCALE))).save(os.path.join(HERE, "..", "..", "mod-art", "lightning_reed_powered.png"))
