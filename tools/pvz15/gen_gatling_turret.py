"""v5.21: the Gatling Pea Turret from Bubba's own drawing, tools/pvz15/gatling_turret_original.webp (already transparent).
Cut in two so he can rise on his stem when he's planted: gatling_turret_head.png (guns, helmet, stem) goes behind
gatling_turret_base.png (the leaves). gatling_turret.png is all of him, for the packet. All three on one canvas, 140 wide.
Run: python tools/pvz15/gen_gatling_turret.py, then gen_modart.py"""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
WIDE = 140
STEM_BELOW = 6   # rows of stem the head keeps behind the leaves

im = Image.open(os.path.join(HERE, "gatling_turret_original.webp")).convert("RGBA")
im = im.crop(im.getchannel("A").point(lambda a: 255 if a > 8 else 0).getbbox())
scale = WIDE / im.width
im = im.resize((WIDE, round(im.height * scale)), Image.LANCZOS)
im.save(os.path.join(OUT, "gatling_turret.png"))


def split_row(x):
    """the first row of the leaves in this column, in the original's pixels (cropped)"""
    ox = x / scale
    if ox < 185:
        return 526   # the left leaf, beside the stem
    if ox > 705:
        return 583   # under the lower guns
    if 520 < ox < 640:
        return 551   # the tip of the right leaf
    return 564


head = im.copy()
base = im.copy()
for x in range(im.width):
    cut = round(split_row(x) * scale)
    stem = 185 <= x / scale <= 330
    for y in range(im.height):
        if y >= cut + (STEM_BELOW if stem else 0):
            head.putpixel((x, y), (0, 0, 0, 0))
        if y < cut:
            base.putpixel((x, y), (0, 0, 0, 0))
head.save(os.path.join(OUT, "gatling_turret_head.png"))
base.save(os.path.join(OUT, "gatling_turret_base.png"))
print(im.size)
