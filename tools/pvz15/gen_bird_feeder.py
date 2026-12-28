"""v4.62: a stand-in picture for the Bird Feeder until Bubba draws one: mod-art/bird_feeder_draft.png, a little wooden
house full of seeds on a green stem. (Give Bubba's picture a new name: an old copy in the player's art folder wins.)
Run: python tools/pvz15/gen_bird_feeder.py, then gen_modart.py"""
import os
from PIL import Image, ImageDraw

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "mod-art")
W, H, UP = 72, 88, 8
INK = (40, 24, 12, 255)

im = Image.new("RGBA", (W * UP, H * UP), (0, 0, 0, 0))
d = ImageDraw.Draw(im)


def pt(points):
    return [(x * UP, y * UP) for x, y in points]


def shape(points, fill, line=1.6):
    d.polygon(pt(points), fill=fill)
    p = pt(points + points[:1] + points[1:2])
    d.line(p, fill=INK, width=int(line * UP), joint="curve")


def oval(x, y, rx, ry, fill, line=1.4):
    d.ellipse([(x - rx - line / 2) * UP, (y - ry - line / 2) * UP, (x + rx + line / 2) * UP, (y + ry + line / 2) * UP], fill=INK)
    d.ellipse([(x - rx + line / 2) * UP, (y - ry + line / 2) * UP, (x + rx - line / 2) * UP, (y + ry - line / 2) * UP], fill=fill)


# the stem and its leaves
shape([(33, 52), (39, 52), (38, 84), (34, 84)], (70, 150, 45, 255))
shape([(35, 82), (24, 72), (10, 74), (5, 83), (18, 80), (30, 85)], (95, 185, 55, 255))
shape([(37, 82), (48, 72), (62, 74), (67, 83), (54, 80), (42, 85)], (95, 185, 55, 255))
# the tray, the glass with the seeds, the roof
shape([(17, 28), (55, 28), (52, 48), (20, 48)], (205, 232, 240, 255))
shape([(18, 36), (28, 33), (37, 37), (46, 33), (54, 36), (52, 48), (20, 48)], (225, 180, 85, 255), 1.0)
for x, y in ((23, 45), (30, 46), (41, 46), (48, 45), (22, 39), (50, 39)):
    oval(x, y, 2.3, 1.6, (120, 75, 35, 255), 0.7)
shape([(7, 48), (65, 48), (61, 56), (11, 56)], (165, 105, 55, 255))
shape([(36, 5), (66, 28), (60, 33), (36, 15), (12, 33), (6, 28)], (190, 70, 45, 255))
shape([(36, 15), (56, 30), (16, 30)], (170, 112, 62, 255))
# his face
for x in (30, 43):
    oval(x, 39, 3.6, 4.3, (255, 255, 255, 255), 1.2)
    d.ellipse([(x - 0.4) * UP, 38 * UP, (x + 2.4) * UP, 42 * UP], fill=INK)
d.arc([31 * UP, 40 * UP, 42 * UP, 47 * UP], 20, 160, fill=INK, width=int(1.4 * UP))
im.convert("RGBa").resize((W, H), Image.LANCZOS).convert("RGBA").save(os.path.join(OUT, "bird_feeder_draft.png"))
