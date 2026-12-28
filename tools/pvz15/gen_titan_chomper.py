"""v5.24: the Titan Chomper Maw from Bubba's own drawing, tools/pvz15/titan_chomper_original.webp (already transparent).
Cut in three so his mouth can close, all on one canvas, 170 wide:
  titan_chomper_body.png   leaves, vines, the inside of his mouth, tongue and lower jaw
  titan_chomper_jaw.png    the upper jaw, turned around HINGE by TitanChomper_Draw
  titan_chomper_lip.png    the lower lip and its teeth again, in front of the upper jaw
titan_chomper.png is all of him, for the packet.
Run: python tools/pvz15/gen_titan_chomper.py, then gen_modart.py (needs opencv-python for the filled-in spots)"""
import os
import cv2
import numpy as np
from PIL import Image, ImageDraw, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
WIDE = 170
HINGE = (352, 372)   # in the drawing's pixels

# the upper jaw with its spikes and teeth, the tusk (it belongs to the lower jaw, in front), the lower lip with its teeth
JAW = [(312, 330), (330, 290), (348, 232), (390, 190), (440, 181), (474, 166), (504, 148), (486, 52), (560, 0),
       (896, 0), (896, 262), (842, 292), (815, 250), (790, 292), (780, 268), (766, 324), (744, 276), (720, 342), (704, 310), (684, 382), (672, 340), (640, 466),
       (612, 372), (576, 384), (572, 430), (544, 390), (452, 402), (440, 442), (420, 402), (385, 385), (366, 362), (345, 345)]
TUSK = [(494, 286), (520, 380), (552, 545), (505, 535), (458, 480), (468, 380)]
LIP = [(312, 330), (345, 340), (362, 350), (385, 382), (400, 428), (455, 485), (468, 380), (494, 286), (520, 380), (546, 500), (596, 432), (608, 560),
       (668, 570), (683, 538), (700, 572), (766, 560), (740, 520), (776, 446), (786, 540), (800, 452), (842, 510), (832, 500), (862, 404), (880, 510),
       (892, 540), (870, 610), (700, 692), (560, 680), (430, 600), (340, 480)]


def mask(poly, size):
    m = Image.new("L", size, 0)
    ImageDraw.Draw(m).polygon(poly, fill=255)
    return np.array(m)


def fill(rgb, hole):
    return cv2.inpaint(rgb, hole, 9, cv2.INPAINT_TELEA)


def small(rgba, name):
    im = Image.fromarray(rgba, "RGBA")
    im = im.convert("RGBa").resize((WIDE, round(im.height * WIDE / im.width)), Image.LANCZOS).convert("RGBA")
    im.save(os.path.join(OUT, name + ".png"))
    return im


im = Image.open(os.path.join(HERE, "titan_chomper_original.webp")).convert("RGBA")
a = np.array(im)
rgb, alpha = a[..., :3].copy(), a[..., 3]
jaw, tusk, lip = (mask(p, im.size) for p in (JAW, TUSK, LIP))

# the upper jaw, with the tusk's spot painted over
jaw_rgb = fill(rgb, cv2.dilate(tusk, np.ones((9, 9), np.uint8)))
jaw_a = np.where(jaw > 0, alpha, 0).astype(np.uint8)
jaw_im = np.dstack([jaw_rgb, jaw_a])

# what is left behind it: the dark inside of his mouth where the jaw hung over it, nothing where it stood out over the grass
throat = mask([(330, 330), (420, 250), (600, 300), (700, 330), (720, 400), (640, 470), (400, 430), (360, 390)], im.size)
body = a.copy()
bump = mask([(478, 186), (478, 158), (500, 142), (520, 142), (520, 186)], im.size)   # a bit of his head behind the first spike
gone = ((jaw > 0) | (bump > 0)) & (tusk == 0)
body[gone & (throat == 0), 3] = 0
body[gone & (throat > 0), :3] = (62, 12, 84)
# a leaf in the shade between the other leaves and his head, for when the jaw tips forward
shade = mask([(312, 334), (330, 288), (350, 236), (392, 194), (440, 180), (484, 172), (500, 185), (490, 240), (440, 300), (360, 340)], im.size)
edge = shade - cv2.erode(shade, np.ones((9, 9), np.uint8))
body[gone & (shade > 0)] = (30, 92, 24, 255)
body[gone & (edge > 0)] = (14, 34, 12, 255)
lip_im = np.dstack([rgb, np.where(lip > 0, alpha, 0).astype(np.uint8)])

small(a, "titan_chomper")
for arr, name in ((body, "titan_chomper_body"), (jaw_im, "titan_chomper_jaw"), (lip_im, "titan_chomper_lip")):
    s = small(arr, name)
s = WIDE / im.width
print(s, "hinge", HINGE[0] * s, HINGE[1] * s, "size", WIDE, round(im.height * s))

if os.environ.get("PREVIEW"):   # the mouth at a few angles, full size
    sheet = Image.new("RGB", (im.width * 2, im.height * 2), (90, 150, 60))
    for i, deg in enumerate((0, 9, 18, 26)):
        at = (i % 2 * im.width, i // 2 * im.height)
        f = Image.fromarray(body, "RGBA")
        f.alpha_composite(Image.fromarray(jaw_im, "RGBA").rotate(-deg, Image.BICUBIC, center=HINGE))
        f.alpha_composite(Image.fromarray(lip_im, "RGBA"))
        sheet.paste(f, at, f)
    sheet.save(os.environ["PREVIEW"])
