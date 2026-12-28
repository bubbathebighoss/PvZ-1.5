"""v5.37: Bubba's Iceberg Lettuce (Iceberg.h), iceberg_lettuce_original.jpg with the pale paper around him cut away.
Run: python tools/pvz15/gen_iceberg.py, then gen_modart.py. (A new picture needs a new file name.)"""
import os
from PIL import Image, ImageChops, ImageDraw, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
im = Image.open(os.path.join(HERE, "iceberg_lettuce_original.jpg")).convert("RGB")
KEY = (255, 0, 255)
flood = im.copy()
for x, y in ((0, 0), (im.width - 1, 0), (0, im.height - 1), (im.width - 1, im.height - 1)):
    if flood.getpixel((x, y)) != KEY:
        ImageDraw.floodfill(flood, (x, y), KEY, thresh=75)
mask = ImageChops.difference(flood, Image.new("RGB", im.size, KEY)).convert("L").point(lambda v: 255 if v else 0)
mask = mask.filter(ImageFilter.MinFilter(9)).filter(ImageFilter.GaussianBlur(1.5))
im = im.convert("RGBA")
im.putalpha(mask)
im = im.crop(mask.point(lambda a: 255 if a > 8 else 0).getbbox())
im = im.convert("RGBa").resize((round(im.width * 62 / im.height), 62), Image.LANCZOS).convert("RGBA")
im = im.filter(ImageFilter.UnsharpMask(1, 60, 2))   # the drawing came in a bit blurry
im.save(os.path.join(HERE, "..", "..", "mod-art", "iceberg_lettuce.png"))
print(im.size)
