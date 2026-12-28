"""v4.45: cuts Bubba's Bigfoot Zombie (an animated gif on a lawn) out of the grass, 12 frames for mod-art/.
Run: python tools/pvz15/gen_bigfoot.py, then gen_modart.py"""
import os
from collections import deque
from PIL import Image, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
FRAMES = 12
BODY_X = 88      # the middle of his body, which goes in the middle of the picture
TALL = 142       # height in the game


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
    # the gif is dots of a few colors, so grass is told from fur on a slightly blurred copy
    soft = im.filter(ImageFilter.GaussianBlur(0.8)).load()
    hard = im.load()

    def grass(x, y):
        if x in (0, w - 1) or y < 4 or y > h - 5:
            return True
        r, g, b = soft[x, y]
        if g > r * 1.6 and g > b * 1.4 and g > 30:
            return True
        r, g, b = hard[x, y]
        return g > 90 and g > r * 1.9 and g > b * 1.7

    him = [[not grass(x, y) for x in range(w)] for y in range(h)]
    mask = Image.new("L", (w, h), 0)
    m = mask.load()
    for x, y in pieces(him, w, h)[0]:
        m[x, y] = 255
    # small holes inside him are his own dots, not grass
    holes = pieces([[m[x, y] == 0 for x in range(w)] for y in range(h)], w, h)
    for hole in holes[1:]:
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
            top = int(max(r, b) * 1.06)
            if g > top:
                p[x, y] = (r, top, b)
    res = res.convert("RGBA")
    res.putalpha(mask)
    return res


gif = Image.open(os.path.join(HERE, "bigfoot_original.gif"))
cuts = []
for i in range(FRAMES):
    gif.seek(i * gif.n_frames // FRAMES)
    cuts.append(cut(gif.convert("RGB")))
boxes = [c.getbbox() for c in cuts]
left, top, right, bottom = min(b[0] for b in boxes), min(b[1] for b in boxes), max(b[2] for b in boxes), max(b[3] for b in boxes)
half = max(BODY_X - left, right - BODY_X)
scale = TALL / (bottom - top)
for i, c in enumerate(cuts):
    pic = Image.new("RGBA", (half * 2, bottom - top), (0, 0, 0, 0))
    pic.paste(c, (half - BODY_X, -top))
    pic = pic.convert("RGBa").resize((round(pic.width * scale), TALL), Image.LANCZOS).convert("RGBA")
    pic.save(os.path.join(OUT, f"bigfoot_{i}.png"))
