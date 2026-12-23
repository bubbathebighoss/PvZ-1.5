"""v4.74: the Spore Shooter from Bubba's own drawing, tools/pvz15/spore_shooter_original.svg, rendered 800 tall with Chromium
as spore_shooter_render.png: mod-art/spore_shooter.png, 56 tall (a bit bigger than a Puff-shroom).
Run: python tools/pvz15/gen_spore_shooter.py, then gen_modart.py"""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
TALL = 56
im = Image.open(os.path.join(HERE, "spore_shooter_render.png")).convert("RGBA")
im = im.crop(im.getchannel("A").point(lambda a: 255 if a > 8 else 0).getbbox())
im = im.convert("RGBa").resize((round(im.width * TALL / im.height), TALL), Image.LANCZOS).convert("RGBA")
im.save(os.path.join(HERE, "..", "..", "mod-art", "spore_shooter.png"))
print(im.size)
