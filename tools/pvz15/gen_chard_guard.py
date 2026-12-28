"""v4.39: cuts Bubba's Chard Guard picture into his 4 looks (3, 2, 1 and 0 leaves) for mod-art/.
The front (right) leaf goes first, then the back (left) one, then the big one on top.
Run: python tools/pvz15/gen_chard_guard.py, then gen_modart.py"""
import os
from PIL import Image, ImageChops, ImageDraw, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
CROP = (50, 8, 154, 130)
S = 8            # the shapes below are in pixels of the crop, 8 times as big
TALL = 84        # height of the full plant in the game

RIGHT = [(612, 345), (600, 385), (565, 432), (560, 470), (582, 500), (575, 560), (562, 650), (560, 700), (840, 700), (840, 300), (640, 300)]
LEFT = [(0, 380), (118, 380), (126, 440), (124, 560), (128, 625), (150, 680), (190, 735), (215, 775), (0, 780)]
BODY = [(228, 905), (236, 830), (240, 795), (190, 742), (150, 690), (165, 680), (215, 712), (250, 735), (258, 640), (262, 600), (250, 545), (225, 520),
        (278, 540), (276, 480), (296, 425), (345, 362), (400, 325), (458, 296), (440, 345), (412, 395), (436, 410), (434, 478), (420, 482), (450, 530),
        (492, 615), (508, 625), (520, 590), (552, 545), (580, 498), (572, 580), (556, 650), (558, 800), (556, 908), (470, 944), (400, 950), (300, 934)]


def mask(size, poly):
    m = Image.new("L", (size[0] * S, size[1] * S), 0)
    ImageDraw.Draw(m).polygon(poly, fill=255)
    return m.resize(size, Image.LANCZOS)


def outlined(im, before):
    """A dark line where a leaf was cut off"""
    a = im.getchannel("A")
    inner = a.filter(ImageFilter.MinFilter(3))
    edge = ImageChops.subtract(a, inner)
    old = before.getchannel("A")
    was_edge = ImageChops.subtract(old, old.filter(ImageFilter.MinFilter(3)))
    edge = ImageChops.subtract(edge, was_edge)
    line = Image.new("RGBA", im.size, (18, 10, 6, 255))
    out = Image.composite(line, im, edge)
    out.putalpha(a)
    return out


full = Image.open(os.path.join(HERE, "chard_guard_original.webp")).convert("RGBA").crop(CROP)
looks = {3: full}
two = full.copy()
two.putalpha(ImageChops.multiply(full.getchannel("A"), ImageChops.invert(mask(full.size, RIGHT))))
looks[2] = outlined(two, full)
one = two.copy()
one.putalpha(ImageChops.multiply(two.getchannel("A"), ImageChops.invert(mask(full.size, LEFT))))
looks[1] = outlined(one, full)
none = full.copy()
none.putalpha(ImageChops.multiply(full.getchannel("A"), mask(full.size, BODY)))
looks[0] = outlined(none, full)
scale = TALL / full.height
size = (round(full.width * scale), TALL)
for n, im in looks.items():
    im.convert("RGBa").resize(size, Image.LANCZOS).convert("RGBA").save(os.path.join(OUT, f"chard_guard_{n}.png"))
