"""v4.87: the Star-shroom from Bubba's own drawing, tools/pvz15/star_shroom_original.webp (already transparent):
mod-art/star_shroom.png, 72 wide (about a Starfruit).
Run: python tools/pvz15/gen_star_shroom.py, then gen_modart.py"""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
WIDE = 72
im = Image.open(os.path.join(HERE, "star_shroom_original.webp")).convert("RGBA")
im = im.crop(im.getchannel("A").point(lambda a: 255 if a > 8 else 0).getbbox())
im = im.convert("RGBa").resize((WIDE, round(im.height * WIDE / im.width)), Image.LANCZOS).convert("RGBA")
im.save(os.path.join(HERE, "..", "..", "mod-art", "star_shroom.png"))
print(im.size)
