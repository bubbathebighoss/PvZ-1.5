# PvZ 1.5 (v4.01): Bubba's Solar Pea picture -> mod-art/solar_pea_small.png (the drawn shadow under him cut off, since he flies)
import sys
from PIL import Image
src = sys.argv[1] if len(sys.argv) > 1 else "tools/pvz15/solar_pea_original.webp"
im = Image.open(src).convert("RGBA")
im = im.crop((0, 0, im.width, 225))        # rows 228+ are the shadow
im = im.crop(im.getbbox())
h = 64   # v4.04: smaller again, under a new name so an older copy in the art folder (pvz15_art/solar_pea.png, 100 tall) is not used
im = im.resize((round(im.width * h / im.height), h), Image.LANCZOS)
im.save("mod-art/solar_pea_small.png")
print(im.size)
