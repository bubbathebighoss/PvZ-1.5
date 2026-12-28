"""PvZ 1.5 (v5.08): Bubba's Jicamagicker (jicamagicker_original.webp, already transparent) -> mod-art/jicamagicker.png, 82 tall."""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
HEIGHT = 82

im = Image.open(os.path.join(HERE, 'jicamagicker_original.webp')).convert('RGBA')
im = im.crop(im.getbbox())
im = im.convert('RGBa').resize((round(im.width * HEIGHT / im.height), HEIGHT), Image.LANCZOS).convert('RGBA')
im.save(os.path.join(HERE, '..', '..', 'mod-art', 'jicamagicker.png'))

# v5.21: the same picture in two, so he can lift his hat: jicamagicker_hat.png goes in front of jicamagicker_bare.png,
# whose bald top (hidden under the hat) is drawn here
from PIL import ImageDraw

BIG = 8


BRIM = [(10, 31), (12.5, 30), (23, 27), (32, 25), (42, 21.5), (51, 18)]   # the lower edge of its brim


def brim(x):
    for (x1, y1), (x2, y2) in zip(BRIM, BRIM[1:]):
        if x1 <= x <= x2:
            return y1 + (y2 - y1) * (x - x1) / (x2 - x1)
    return -99


hat = im.copy()
bare = im.copy()
for x in range(im.width):
    for y in range(im.height):
        if y > brim(x):
            hat.putpixel((x, y), (0, 0, 0, 0))
        if y <= brim(x) + 1.6:
            bare.putpixel((x, y), (0, 0, 0, 0))
dome = Image.new('RGBA', (60 * BIG, 30 * BIG), (0, 0, 0, 0))
draw = ImageDraw.Draw(dome)
draw.ellipse([15 * BIG, 14 * BIG, 50 * BIG, 32 * BIG], fill=(214, 189, 137, 255), outline=(30, 22, 14, 255), width=round(1.4 * BIG))
draw.ellipse([22 * BIG, 17 * BIG, 34 * BIG, 21 * BIG], fill=(232, 212, 166, 255))
dome = dome.rotate(16, resample=Image.BICUBIC, center=(30 * BIG, 18 * BIG)).resize((60, 30), Image.LANCZOS)
top = Image.new('RGBA', im.size, (0, 0, 0, 0))
top.alpha_composite(dome, (0, 6))
top.alpha_composite(bare)
hat.save(os.path.join(HERE, '..', '..', 'mod-art', 'jicamagicker_hat.png'))
top.save(os.path.join(HERE, '..', '..', 'mod-art', 'jicamagicker_bare.png'))
