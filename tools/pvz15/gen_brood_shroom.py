"""v5.34: the Brood-shroom from Bubba's own drawing, tools/pvz15/brood_shroom_original.webp (already see-through), cropped and
scaled to two tiles wide: mod-art/brood_shroom.png.
Run: python tools/pvz15/gen_brood_shroom.py, then gen_modart.py"""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
WIDTH = 158

art = Image.open(os.path.join(HERE, "brood_shroom_original.webp")).convert("RGBA")
art = art.crop(art.getchannel("A").point(lambda a: 255 if a > 20 else 0).getbbox())
# premultiplied, so the see-through edge doesn't bleed into the outline
art = art.convert("RGBa").resize((WIDTH, round(art.height * WIDTH / art.width)), Image.LANCZOS).convert("RGBA")
art.save(os.path.join(HERE, "..", "..", "mod-art", "brood_shroom.png"))
print(art.size)
