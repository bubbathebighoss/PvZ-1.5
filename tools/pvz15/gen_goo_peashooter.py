"""v5.33: the Goo Peashooter from Bubba's own drawing, goo_peashooter_original.png.
Run: python tools/pvz15/gen_goo_peashooter.py, then gen_modart.py. (A new picture needs a new file name.)"""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
TALL = 82

im = Image.open(os.path.join(HERE, "goo_peashooter_original.png")).convert("RGBA")
im = im.crop(im.getchannel("A").point(lambda a: 255 if a > 8 else 0).getbbox())
print("corner alpha", im.getpixel((im.width - 1, im.height - 1))[3], "size", im.size)
im = im.resize((round(im.width * TALL / im.height), TALL), Image.LANCZOS)
im.save(os.path.join(HERE, "..", "..", "mod-art", "goo_peashooter.png"))
print(im.size)
