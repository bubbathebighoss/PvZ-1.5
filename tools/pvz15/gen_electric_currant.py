"""v5.56: Bubba's Electric Currant (ElectricCurrant.h), electric_currant_original.webp with the white paper around him cut away.
The white of his teeth stays: only white that touches the edge of the paper goes.
Run: python tools/pvz15/gen_electric_currant.py, then gen_modart.py. (A new picture needs a new file name.)"""
import os
from PIL import Image, ImageChops, ImageDraw, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
im = Image.open(os.path.join(HERE, "electric_currant_original.webp")).convert("RGB")
KEY = (0, 255, 0)
flood = im.copy()
for x, y in ((0, 0), (im.width - 1, 0), (0, im.height - 1), (im.width - 1, im.height - 1)):
    if flood.getpixel((x, y)) != KEY:
        ImageDraw.floodfill(flood, (x, y), KEY, thresh=40)
mask = ImageChops.difference(flood, Image.new("RGB", im.size, KEY)).convert("L").point(lambda v: 255 if v else 0)
mask = mask.filter(ImageFilter.MinFilter(3)).filter(ImageFilter.GaussianBlur(0.8))
im = im.convert("RGBA")
im.putalpha(mask)
im = im.crop(mask.point(lambda a: 255 if a > 8 else 0).getbbox())
im = im.convert("RGBa").resize((round(im.width * 88 / im.height), 88), Image.LANCZOS).convert("RGBA")
im.save(os.path.join(HERE, "..", "..", "mod-art", "electric_currant.png"))
print(im.size)
