"""v4.77: the Cocoon-shroom from Bubba's own Scratch sprite, tools/pvz15/cocoon_shroom_original.sprite3. Its six costumes
(still, crack, broke, split, opened, OPENED) were rendered at 12x with Chromium into cocoon_sprite/c0..c5.png.
Makes mod-art/cocoon_shroom.png (packet, Almanac) and cocoon_shroom_open_0..5.png, all on the last one's bigger canvas (it has
a glow around it), lined up by the costumes' centers. Run: python tools/pvz15/gen_cocoon_shroom.py, then gen_modart.py"""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
UP = 12           # the renders' scale
WIDE = 62         # the cocoon in the game
CENTERS = [(146.887, 68.637)] * 4 + [(147.087, 68.704), (152.054, 75.404)]   # rotationCenterX/Y in the sprite


def small(im, k):
    size = (round(im.width * k), round(im.height * k))
    return im.convert("RGBa").resize(size, Image.LANCZOS).convert("RGBA")


ims = [Image.open(os.path.join(HERE, "cocoon_sprite", "c%d.png" % i)).convert("RGBA") for i in range(6)]
k = WIDE / ims[0].width
small(ims[0], k).save(os.path.join(OUT, "cocoon_shroom.png"))
for i, im in enumerate(ims):
    canvas = Image.new("RGBA", ims[5].size, (0, 0, 0, 0))
    at = [round((CENTERS[5][a] - CENTERS[i][a]) * UP) for a in (0, 1)]
    canvas.alpha_composite(im.crop((0, 0, min(im.width, canvas.width - at[0]), min(im.height, canvas.height - at[1]))), tuple(at))
    canvas = small(canvas, k)
    canvas.save(os.path.join(OUT, "cocoon_shroom_open_%d.png" % i))
print(canvas.size)
