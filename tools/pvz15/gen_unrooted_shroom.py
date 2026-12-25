"""v4.65: a stand-in picture for the Unrooted-shroom until Bubba draws one: mod-art/unrooted_shroom_draft.png, a little
mushroom standing on his own roots, with a puff ready in his bent-back cap tip. (Give Bubba's picture a new name: an old copy
in the player's art folder wins.) Run: python tools/pvz15/gen_unrooted_shroom.py, then gen_modart.py"""
import os
from PIL import Image, ImageDraw

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "mod-art")
W, H, UP = 72, 70, 8
INK = (45, 28, 50, 255)

im = Image.new("RGBA", (W * UP, H * UP), (0, 0, 0, 0))
d = ImageDraw.Draw(im)


def oval(x, y, rx, ry, fill, line=1.6, target=None):
    t = target or d
    if line:
        t.ellipse([(x - rx - line / 2) * UP, (y - ry - line / 2) * UP, (x + rx + line / 2) * UP, (y + ry + line / 2) * UP], fill=INK)
    t.ellipse([(x - rx + line / 2) * UP, (y - ry + line / 2) * UP, (x + rx - line / 2) * UP, (y + ry - line / 2) * UP], fill=fill)


def limb(points, wide, thin, fill):
    """a root: a curve through 3 points that gets thinner"""
    (x0, y0), (x1, y1), (x2, y2) = points
    for grow, color in ((1.6, INK), (0, fill)):
        for i in range(61):
            t = i / 60
            x = (1 - t) ** 2 * x0 + 2 * t * (1 - t) * x1 + t * t * x2
            y = (1 - t) ** 2 * y0 + 2 * t * (1 - t) * y1 + t * t * y2
            r = (wide + (thin - wide) * t) / 2 + grow
            d.ellipse([(x - r) * UP, (y - r) * UP, (x + r) * UP, (y + r) * UP], fill=color)


ROOT = (176, 134, 92, 255)
for p in (((27, 54), (16, 52), (9, 66)), ((45, 54), (56, 52), (63, 66)), ((32, 56), (25, 60), (24, 67)), ((40, 56), (47, 60), (48, 67))):
    limb(p, 6, 2.6, ROOT)
# the body
oval(36, 46, 15, 13, (232, 212, 178, 255))
oval(33, 43, 10, 8, (246, 231, 203, 255), 0)
# the cap: the top half of an oval with a curved rim
cap = Image.new("RGBA", im.size, (0, 0, 0, 0))
c = ImageDraw.Draw(cap)
oval(36, 34, 29, 24, (150, 92, 190, 255), target=c)
for x, y, rx, ry in ((22, 20, 6, 4.5), (41, 16, 7, 4.5), (55, 28, 4.5, 4.5), (14, 31, 3, 3), (34, 28, 3.6, 2.8)):
    oval(x, y, rx, ry, (205, 160, 232, 255), 0, c)
cut = Image.new("L", im.size, 0)
m = ImageDraw.Draw(cut)
m.rectangle([0, 0, W * UP, 34 * UP], fill=255)
m.ellipse([6 * UP, 28 * UP, 66 * UP, 41 * UP], fill=255)
rim = Image.new("RGBA", im.size, (0, 0, 0, 0))
ImageDraw.Draw(rim).ellipse([5.2 * UP, 27.2 * UP, 66.8 * UP, 41.8 * UP], fill=INK)
ImageDraw.Draw(rim).rectangle([0, 0, W * UP, 34 * UP], fill=(0, 0, 0, 0))
im.alpha_composite(rim)
cap.putalpha(Image.composite(cap.getchannel("A"), Image.new("L", im.size, 0), cut))
im.alpha_composite(cap)
d = ImageDraw.Draw(im)
# the puff on his head
oval(36, 7, 6, 5.5, (214, 150, 240, 255), 1.2)
oval(34, 5.5, 2, 1.6, (246, 220, 255, 255), 0)
# his face
for x in (31, 43):
    oval(x, 46, 3.6, 4.4, (255, 255, 255, 255), 1.2)
    d.ellipse([(x - 0.2) * UP, 45 * UP, (x + 2.6) * UP, 49.4 * UP], fill=INK)
d.arc([32 * UP, 48 * UP, 43 * UP, 55 * UP], 20, 160, fill=INK, width=int(1.4 * UP))
im.convert("RGBa").resize((W, H), Image.LANCZOS).convert("RGBA").save(os.path.join(OUT, "unrooted_shroom_draft.png"))
