"""v4.47: cuts Bubba's Hunter Zombie (an animated gif on a lawn) out of the grass for mod-art/.
hunter_0..12: with his rifle. hunter_bare_0..12: the same frames after a Magnet-shroom took it. hunter_rifle: the rifle on
its own, flying to the magnet. All made from the same picture.
Run: python tools/pvz15/gen_hunter.py, then gen_modart.py"""
import math
import os
from collections import deque
from PIL import Image, ImageDraw, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
FRAMES = 13
BODY_X = 102     # the middle of his body, which goes in the middle of the picture
SCALE = 0.95
FEET = 138       # below this the grass is in his shadow
# Spots in frame 0. The rifle swings around his back hand, PIVOT, in the other frames
PIVOT = (90, 110)
BARREL = [(18, 88), (48, 95), (64, 97), (64, 100.5), (48, 101), (47, 109), (34, 107), (18, 101)]   # up to his front hand, and over it
RECEIVER = [(62, 96), (90, 99), (95, 107), (92, 111), (86, 109), (83, 112), (62, 110)]
BUTT = [(114, 106), (121, 108), (120, 136), (112, 138), (98, 122), (99, 114)]
HAND = [(47, 103), (62, 104), (65, 109), (60, 116), (47, 109)]
CHEST_X = 82     # right of this the rifle is in front of his coat, left of it there's only grass behind it
COAT, COAT_EDGE = (47, 56, 20), (18, 22, 10)


def pieces(inside, w, h):
    """The connected pieces of the pixels that are True in inside, biggest first."""
    seen = set()
    found = []
    for y in range(h):
        for x in range(w):
            if not inside[y][x] or (x, y) in seen:
                continue
            piece, todo = [], deque([(x, y)])
            seen.add((x, y))
            while todo:
                cx, cy = todo.popleft()
                piece.append((cx, cy))
                for n in ((cx + 1, cy), (cx - 1, cy), (cx, cy + 1), (cx, cy - 1)):
                    if 0 <= n[0] < w and 0 <= n[1] < h and n not in seen and inside[n[1]][n[0]]:
                        seen.add(n)
                        todo.append(n)
            found.append(piece)
    return sorted(found, key=len, reverse=True)


def cut(im):
    w, h = im.size
    # the gif is dots of a few colors, so grass is told from him on a slightly blurred copy. His coat is green too, but darker
    soft = im.filter(ImageFilter.GaussianBlur(0.8)).load()
    hard = im.load()

    def grass(x, y):
        if x in (0, w - 1) or y < 4 or y > h - 5:
            return True
        r, g, b = soft[x, y]
        if g > r * 1.6 and g > b * 1.4 and g > (30 if y > FEET else 97):
            return True
        r, g, b = hard[x, y]
        return g > (90 if y > FEET else 150) and g > r * 1.9 and g > b * 1.7

    him = [[not grass(x, y) for x in range(w)] for y in range(h)]
    mask = Image.new("L", (w, h), 0)
    m = mask.load()
    for x, y in pieces(him, w, h)[0]:
        m[x, y] = 255
    # small holes inside him are his own dots, not grass
    for hole in pieces([[m[x, y] == 0 for x in range(w)] for y in range(h)], w, h)[1:]:
        if len(hole) < 14:
            for x, y in hole:
                m[x, y] = 255
    mask = mask.filter(ImageFilter.MedianFilter(3))
    # the dots smoothed a little, and no green light on his edge
    res = Image.blend(im, im.filter(ImageFilter.GaussianBlur(0.9)), 0.75)
    p = res.load()
    for y in range(h):
        for x in range(w):
            r, g, b = p[x, y]
            top = int(max(r, b) * 1.2)
            if g > top:
                p[x, y] = (r, top, b)
    res = res.convert("RGBA")
    res.putalpha(mask)
    return res


def tip(im):
    """How high the end of the barrel is"""
    a = im.getchannel("A")
    left = a.getbbox()[0]
    ys = [y for y in range(im.height) for x in range(left, left + 3) if a.getpixel((x, y)) > 128]
    return sum(ys) / len(ys)


def swung(poly, angle):
    c, s = math.cos(angle), math.sin(angle)
    return [(PIVOT[0] + (x - PIVOT[0]) * c - (y - PIVOT[1]) * s, PIVOT[1] + (x - PIVOT[0]) * s + (y - PIVOT[1]) * c) for x, y in poly]


def poly_mask(size, *polys):
    mask = Image.new("L", size, 0)
    d = ImageDraw.Draw(mask)
    for poly in polys:
        d.polygon(poly, fill=255)
    return mask


def skin(p):
    r, g, b = p[:3]
    return min(r, g, b) > 70 and max(r, g, b) - min(r, g, b) < 45


def without_rifle(im, angle):
    res = im.copy()
    p = res.load()
    gun = poly_mask(im.size, swung(BARREL, angle), swung(RECEIVER, angle)).load()
    butt = poly_mask(im.size, BUTT).load()
    hand = poly_mask(im.size, swung(HAND, angle)).load()
    for y in range(im.height):
        for x in range(im.width):
            if not p[x, y][3]:
                continue
            r, g, b = p[x, y][:3]
            if butt[x, y] and r > g * 1.35:
                # the end of the stock under his arm becomes the tail of his coat
                k = min(1.0, r / 150)
                p[x, y] = (int(COAT[0] * k), int(COAT[1] * k), int(COAT[2] * k), 255)
            elif hand[x, y] and r > g * 1.3:
                p[x, y] = (52, 60, 48, 255)   # the wood between his fingers
            elif gun[x, y] and not (hand[x, y] and skin(p[x, y])) and not (x > 80 and skin(p[x, y])):
                if x >= CHEST_X:
                    p[x, y] = COAT + (255,)
                elif x >= CHEST_X - 2:
                    p[x, y] = COAT_EDGE + (255,)
                else:
                    p[x, y] = (0, 0, 0, 0)
    # only what's still joined to him
    a = res.getchannel("A").load()
    keep = set(pieces([[a[x, y] > 0 for x in range(im.width)] for y in range(im.height)], im.width, im.height)[0])
    for y in range(im.height):
        for x in range(im.width):
            if a[x, y] and (x, y) not in keep:
                p[x, y] = (0, 0, 0, 0)
    return res


def make_rifle(im):
    """The rifle from frame 0, with the parts his hands hide drawn in"""
    gun = Image.new("RGBA", im.size, (0, 0, 0, 0))
    d = ImageDraw.Draw(gun)
    d.polygon([(90, 100), (121, 116), (119, 135), (111, 137), (98, 118), (88, 112)], fill=(20, 10, 6, 255))      # the stock
    d.polygon([(91, 102), (119, 117), (117, 133), (112, 134), (99, 116), (90, 110)], fill=(150, 66, 26, 255))
    d.polygon([(46, 98), (66, 99), (66, 110), (46, 108)], fill=(20, 10, 6, 255))                                 # under his front hand
    d.polygon([(46, 101), (66, 102), (66, 108), (46, 106)], fill=(150, 66, 26, 255))
    body = im.copy()
    p = body.load()
    for y in range(im.height):
        for x in range(im.width):
            if x > 88 or (x < 65 and p[x, y][3] and skin(p[x, y])):
                p[x, y] = (0, 0, 0, 0)
    gun.paste(body, (0, 0), Image.composite(poly_mask(im.size, BARREL, RECEIVER[:3] + RECEIVER[4:]), Image.new("L", im.size, 0), body.getchannel("A")))
    return gun.crop(gun.getbbox())


def small(im):
    return im.convert("RGBa").resize((round(im.width * SCALE), round(im.height * SCALE)), Image.LANCZOS).convert("RGBA")


gif = Image.open(os.path.join(HERE, "hunter_original.gif"))
cuts = []
for i in range(FRAMES):
    gif.seek(i * gif.n_frames // FRAMES)
    cuts.append(cut(gif.convert("RGB")))
boxes = [c.getbbox() for c in cuts]
left, top, right, bottom = min(b[0] for b in boxes), min(b[1] for b in boxes), max(b[2] for b in boxes), max(b[3] for b in boxes)
half = max(BODY_X - left, right - BODY_X)
first = tip(cuts[0])
for i, c in enumerate(cuts):
    angle = math.atan2(first - tip(c), PIVOT[0] - left)
    for name, pic in ((f"hunter_{i}", c), (f"hunter_bare_{i}", without_rifle(c, angle))):
        out = Image.new("RGBA", (half * 2, bottom - top), (0, 0, 0, 0))
        out.paste(pic, (half - BODY_X, -top))
        small(out).save(os.path.join(OUT, name + ".png"))
small(make_rifle(cuts[0])).save(os.path.join(OUT, "hunter_rifle.png"))
