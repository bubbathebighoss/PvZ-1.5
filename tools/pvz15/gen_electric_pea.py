"""v5.57: Bubba's Electric Pea (ElectricPea.h), electric_pea_original.webp with the empty edge cut away, at its own size.
Also his orb, electric_pea_orb.png, a glowing ball drawn here in the colors of his head.
Run: python tools/pvz15/gen_electric_pea.py, then gen_modart.py. (A new picture needs a new file name.)"""
import math
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ART = os.path.join(HERE, "..", "..", "mod-art")
im = Image.open(os.path.join(HERE, "electric_pea_original.webp")).convert("RGBA")
im = im.crop(im.getchannel("A").point(lambda a: 255 if a > 8 else 0).getbbox())
im.save(os.path.join(ART, "electric_pea.png"))
print("electric_pea", im.size)

SIZE, BIG = 48, 4
orb = Image.new("RGBA", (SIZE * BIG, SIZE * BIG))
px = orb.load()
MID = SIZE * BIG / 2 - 0.5
for y in range(SIZE * BIG):
    for x in range(SIZE * BIG):
        r = math.hypot(x - MID, y - MID) / BIG
        if r <= 13:      # the ball: white in the middle, teal at the edge
            t = max(0.0, (r - 5) / 8)
            px[x, y] = (round(255 - 165 * t), round(255 - 25 * t), round(255 - 45 * t), 255)
        elif r < 23:     # the glow
            px[x, y] = (110, 240, 225, round(150 * (1 - (r - 13) / 10) ** 2))
orb = orb.convert("RGBa").resize((SIZE, SIZE), Image.LANCZOS).convert("RGBA")
orb.save(os.path.join(ART, "electric_pea_orb.png"))
