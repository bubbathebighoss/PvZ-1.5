# PvZ 1.5 (v4.01): Bubba's Solar Pea picture -> mod-art/solar_pea_82.png (the drawn shadow under him cut off, since he flies)
# v4.07: superseded by Bubba's Scratch sprite, see gen_gods_sprite.py (solar_pea_b.png)
import sys
from PIL import Image
src = sys.argv[1] if len(sys.argv) > 1 else "tools/pvz15/solar_pea_original.webp"
im = Image.open(src).convert("RGBA")
im = im.crop((0, 0, im.width, 225))        # rows 228+ are the shadow
im = im.crop(im.getbbox())
h = 82   # v4.05 (Bubba: "a bit bigger"): 82 tall, saved as solar_pea_82 so an older copy in the art folder is not used
im = im.resize((round(im.width * h / im.height), h), Image.LANCZOS)
im.save("mod-art/solar_pea_82.png")
print(im.size)
