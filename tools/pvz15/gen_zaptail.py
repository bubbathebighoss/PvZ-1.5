"""v4.65: Bubba's Zaptail (zaptail_original.webp, already cut out), made small: mod-art/zaptail_1.png .. zaptail_5.png, 1 to 5
of them on one tile (_1 is the packet too), and mod-art/zaptail_cloud.png, the storm cloud 5 of them make with Plant Food (drawn
here). Prints kTips for LightningReed.cpp: where each one's zap leaves from, counted from the plant's top left corner.
Run: python tools/pvz15/gen_zaptail.py, then gen_modart.py"""
import os
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
H = 58

art = Image.open(os.path.join(HERE, "zaptail_original.webp")).convert("RGBA")
art = art.crop(art.getbbox())
W = round(art.width * H / art.height)
tail = art.convert("RGBa").resize((W, H), Image.LANCZOS).convert("RGBA")
TIP = (W * 0.42, 1)

# where each one stands (its left and top), the back ones first
SPOTS = [
    [(20, 14)],
    [(4, 12), (38, 14)],
    [(20, 0), (2, 14), (38, 14)],
    [(8, 0), (36, 0), (-1, 14), (42, 14)],
    [(6, 0), (36, 0), (-5, 14), (20, 16), (45, 14)],
]
rows = []
for n, spots in enumerate(SPOTS, 1):
    left, top = min(x for x, _ in spots), min(y for _, y in spots)
    size = (max(x for x, _ in spots) + W - left, max(y for _, y in spots) + H - top)
    im = Image.new("RGBA", size, (0, 0, 0, 0))
    for x, y in spots:
        im.alpha_composite(tail, (x - left, y - top))
    im.save(os.path.join(OUT, f"zaptail_{n}.png"))
    # MegaGatling_DrawPlantPicture: middle at 44, bottom at 84
    tips = [(44 - size[0] / 2 + x - left + TIP[0], 84 - size[1] + y - top + TIP[1]) for x, y in spots]
    rows.append("{ " + ", ".join("{ %.1ff, %.1ff }" % t for t in tips) + " }")
print(",\n    ".join(rows))

# the storm cloud
UP = 6
im = Image.new("RGBA", (130 * UP, 74 * UP), (0, 0, 0, 0))
d = ImageDraw.Draw(im)
PUFFS = [(28, 46, 22, 18), (52, 30, 26, 24), (82, 28, 25, 22), (104, 46, 21, 18), (66, 50, 34, 18)]
for grow, dy, color in ((1.5, 0, (26, 30, 48, 255)), (0, 0, (74, 82, 112, 255)), (-5, -4, (106, 116, 150, 255)), (-11, -8, (138, 149, 184, 255))):
    for x, y, rx, ry in PUFFS:
        d.ellipse([(x - rx - grow) * UP, (y + dy - ry - grow) * UP, (x + rx + grow) * UP, (y + dy + ry + grow) * UP], fill=color)
im.convert("RGBa").resize((130, 74), Image.LANCZOS).convert("RGBA").save(os.path.join(OUT, "zaptail_cloud.png"))
