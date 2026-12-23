"""v4.94: Blovepeater from Bubba's own Scratch sprite, tools/pvz15/blovepeater_original.sprite3. Its two costumes (the peashooter;
the awake Blover and the tired face) were rendered at 6x with Chromium into blovepeater_sprite/. Makes mod-art/blovepeater_<left><right>.png,
one letter for each Blover: r ready, t tired, a / b blowing (petals turned). All on one canvas.
Run: python tools/pvz15/gen_blovepeater.py, then gen_modart.py"""
import os
import numpy as np
from PIL import Image, ImageDraw
from scipy import ndimage

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
TALL = 88                       # the whole plant in the game
AWAKE, TIRED, RADIUS = (359, 347), (1147, 362), 176    # middles of the two faces in the costume, and their size
BOX = 960                       # one Blover's square, face in the middle
BLOVER = 0.56                   # Blover size next to the peashooter
CANVAS, BASE_AT = (1040, 850), (90, 0)
SPOTS = {0: (222, 622), 1: (790, 622)}                 # where the faces go
FOOT = (500, 770)

base = Image.open(os.path.join(HERE, "blovepeater_sprite", "base.png")).convert("RGBA")
blovers = Image.open(os.path.join(HERE, "blovepeater_sprite", "blovers.png")).convert("RGBA")


def cut(middle, x0, x1):
    im = Image.new("RGBA", (BOX, BOX), (0, 0, 0, 0))
    im.paste(blovers.crop((x0, 0, x1, blovers.height)), (BOX // 2 - middle[0] + x0, BOX // 2 - middle[1]))
    a = np.array(im)
    labels, _ = ndimage.label(a[..., 3] > 0)
    a[labels != labels[BOX // 2, BOX // 2]] = 0         # the stray dot beside the awake one
    return Image.fromarray(a)


awake, tired = cut(AWAKE, 0, 800), cut(TIRED, 900, blovers.width)
a = np.array(awake)
yy, xx = np.mgrid[:BOX, :BOX] - BOX // 2
far = np.hypot(xx, yy)
rgb = a[..., :3].astype(int)
green = (abs(rgb - (37, 84, 0)).sum(-1) < 60) & (a[..., 3] > 0)
petals = a.copy()
petals[~green | (far < RADIUS - 22)] = 0
labels, n = ndimage.label(petals[..., 3] > 0)
sizes = ndimage.sum(petals[..., 3] > 0, labels, range(1, n + 1))
leaves = []                     # (angle, picture), each reaching in under the face
for i in np.argsort(sizes)[::-1][:4]:
    one = petals.copy()
    one[labels != i + 1] = 0
    cy, cx = ndimage.center_of_mass(one[..., 3] > 0)
    leaves.append((np.degrees(np.arctan2(BOX / 2 - cy, cx - BOX / 2)), Image.fromarray(one)))

# The awake face alone: a plain round one like the tired one's, with its eyes and smile
face = Image.new("RGBA", (BOX, BOX), (0, 0, 0, 0))
d, c = ImageDraw.Draw(face), BOX // 2
d.ellipse((c - RADIUS, c - RADIUS, c + RADIUS, c + RADIUS), fill=(0, 0, 0, 255))
d.ellipse((c - RADIUS + 18, c - RADIUS + 18, c + RADIUS - 18, c + RADIUS - 18), fill=(86, 184, 0, 255))
marks = a.copy()
marks[(rgb.sum(-1) > 60) | (far > RADIUS - 30)] = 0
face.alpha_composite(Image.fromarray(marks))


def turned(by):
    im = Image.new("RGBA", (BOX, BOX), (0, 0, 0, 0))
    for angle, leaf in leaves:
        im.alpha_composite(leaf.rotate(by(angle), Image.BICUBIC))
    return im


def hang(angle):                # every petal toward the ground
    goal = {0: -38, 1: 12, 2: -150, 3: -95}[min(range(4), key=lambda q: abs((angle - (0, 90, -160, -90)[q] + 180) % 360 - 180))]
    return goal - angle


def blover(look):
    if look == "r":
        return awake
    im = turned(hang if look == "t" else (lambda _: -30) if look == "a" else (lambda _: -60))
    if look == "t":
        p = np.array(im).astype(float)
        p[..., :3] = p[..., :3] * 0.7 + np.array((92, 100, 60)) * 0.3
        im = Image.fromarray(p.astype(np.uint8))
    im.alpha_composite(tired if look == "t" else face)
    return im


def small(im, k):
    return im.convert("RGBa").resize((round(im.width * k), round(im.height * k)), Image.LANCZOS).convert("RGBA")


def pose(looks):
    im = Image.new("RGBA", CANVAS, (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    for color, wide in (((0, 0, 0, 255), 40), ((37, 84, 0, 255), 16)):      # their stems
        for x, y in SPOTS.values():
            d.line((x, y, x + (FOOT[0] - x) * 0.45, FOOT[1] + 10, *FOOT), fill=color, width=wide, joint="curve")
    im.alpha_composite(base, BASE_AT)
    for i, look in enumerate(looks):
        b = small(blover(look), BLOVER)
        x, y = SPOTS[i][0] - b.width // 2, SPOTS[i][1] + (14 if look == "t" else 0) - b.height // 2
        layer = Image.new("RGBA", CANVAS, (0, 0, 0, 0))
        layer.paste(b, (x, y))
        im.alpha_composite(layer)
    return small(im, TALL / CANVAS[1])


for looks in ("rr", "ra", "rb", "rt", "at", "bt", "tt", "aa", "bb"):
    im = pose(looks)
    im.save(os.path.join(OUT, "blovepeater_%s.png" % looks))
print(im.size)
