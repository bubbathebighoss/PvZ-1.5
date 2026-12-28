"""v5.09: the Acid-shroom from Bubba's own drawing, tools/pvz15/acid_shroom_original.webp (already transparent):
mod-art/acid_shroom.png, 72 wide.
Run: python tools/pvz15/gen_acid_shroom.py, then gen_modart.py"""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
WIDE = 72
im = Image.open(os.path.join(HERE, "acid_shroom_original.webp")).convert("RGBA")
im = im.resize((WIDE, round(im.height * WIDE / im.width)), Image.LANCZOS)
im.save(os.path.join(HERE, "..", "..", "mod-art", "acid_shroom.png"))
print(im.size)
