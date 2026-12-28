"""v4.43: cuts Bubba's moving Chard Guard (an animated gif on a lawn) out of the grass: mod-art/chard_guard_move_<leaves>_<frame>,
with 3, 2, 1 and 0 leaves (like gen_chard_guard.py: the front right leaf goes first, then the left one, then the big one).
Run: python tools/pvz15/gen_chard_guard_anim.py, then gen_modart.py"""
import math
import os
from collections import deque
from PIL import Image, ImageChops, ImageDraw, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
FRAMES = 12
TALL = 84        # like the still pictures


def cut(im):
    # his outline has gaps: thicken it until the grass can't get into the big leaf
    for thick in (5, 7, 9):
        res = cut_at(im, thick)
        if res.getpixel((95, 40))[3] and res.getpixel((108, 34))[3] and res.getpixel((82, 50))[3]:
            break
    return res


def cut_at(im, thick):
    """Fills in from the edges and stops at his black outline"""
    w, h = im.size
    soft = im.filter(ImageFilter.GaussianBlur(0.7)).load()
    dark = im.split()[1].filter(ImageFilter.MinFilter(thick)).load()

    def grass(x, y):
        return soft[x, y][1] > 80 and soft[x, y][0] < soft[x, y][1] * 0.5

    out = [[False] * w for _ in range(h)]
    q = deque((x, y) for x in range(w) for y in range(h) if x < 44 or x > 158 or y < 8 or y > 133)
    for x, y in q:
        out[y][x] = True
    while q:
        x, y = q.popleft()
        for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= nx < w and 0 <= ny < h and not out[ny][nx] and dark[nx, ny] >= 40 and grass(nx, ny):
                out[ny][nx] = True
                q.append((nx, ny))
    for _ in range(thick // 2):   # the green rim that's left outside the outline
        edge = [(x, y) for y in range(1, h - 1) for x in range(1, w - 1) if not out[y][x] and grass(x, y) and
                (out[y][x - 1] or out[y][x + 1] or out[y - 1][x] or out[y + 1][x])]
        for x, y in edge:
            out[y][x] = True
    alpha = Image.new("L", (w, h), 0)
    a = alpha.load()
    for y in range(h):
        for x in range(w):
            if not out[y][x]:
                a[x, y] = 255
    alpha = alpha.filter(ImageFilter.MinFilter(3)).filter(ImageFilter.MaxFilter(3))
    res = im.filter(ImageFilter.GaussianBlur(0.6)).convert("RGBA")   # the gif's checkered dots
    res.putalpha(alpha)
    return res


if __name__ == "__main__":
    gif = Image.open(os.path.join(HERE, "chard_guard_anim_original.gif"))
    # where the side leaves are, in gif pixels: at the start of the loop, and when they're spread out the most
    right_leaf = ([(125, 46), (122, 52), (119, 62), (117, 72), (116, 84), (117, 92), (117, 100), (160, 100), (160, 40)],
                  [(131, 56), (127, 60), (122, 67), (119, 74), (116, 86), (117, 94), (118, 102), (160, 102), (160, 48)])
    left_leaf = ([(40, 55), (64, 57), (66, 72), (68, 82), (70, 92), (76, 100), (78, 108), (40, 110)],
                 [(40, 60), (64, 61), (67, 70), (70, 82), (73, 94), (80, 104), (78, 112), (40, 112)])

    def shape(size, leaf, t):
        m = Image.new("L", size, 0)
        ImageDraw.Draw(m).polygon([(a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t) for a, b in zip(*leaf)], fill=255)
        return m

    def body_mask(im):
        """His red body and thorns, with the black line around them"""
        w, h = im.size
        px = im.filter(ImageFilter.GaussianBlur(0.8)).load()
        m = Image.new("L", im.size, 0)
        a = m.load()
        for y in range(h):
            for x in range(w):
                r, g, b = px[x, y]
                if r > g * 1.25 and r > 45 or (78 < x < 118 and y > 104 and r > g * 0.8):
                    a[x, y] = 255
        return m.filter(ImageFilter.MinFilter(3)).filter(ImageFilter.MaxFilter(3)).filter(ImageFilter.MaxFilter(3))

    def outlined(im, before):
        """A dark line where a leaf was cut off"""
        a, old = im.getchannel("A"), before.getchannel("A")
        edge = ImageChops.subtract(a, a.filter(ImageFilter.MinFilter(3)))
        edge = ImageChops.subtract(edge, ImageChops.subtract(old, old.filter(ImageFilter.MinFilter(3))))
        res = Image.composite(Image.new("RGBA", im.size, (18, 10, 6, 255)), im, edge)
        res.putalpha(a)
        return res

    def without(im, mask, before):
        res = im.copy()
        res.putalpha(ImageChops.multiply(im.getchannel("A"), ImageChops.invert(mask)))
        return outlined(res, before)

    n = gif.n_frames
    crop = (41, 12, 157, 128)
    scale = TALL / (crop[3] - crop[1])
    size = (round((crop[2] - crop[0]) * scale), TALL)
    for i in range(FRAMES):
        f = i * n // FRAMES
        gif.seek(f)
        raw = gif.convert("RGB")
        t = 0.5 - 0.5 * math.cos(2 * math.pi * f / n)
        full = cut(raw)
        body = body_mask(raw)
        keep = ImageChops.invert(body)
        two = without(full, ImageChops.multiply(shape(full.size, right_leaf, t), keep), full)
        one = without(two, ImageChops.multiply(shape(full.size, left_leaf, t), keep), full)
        none = without(full, keep, full)
        for leaves, im in ((3, full), (2, two), (1, one), (0, none)):
            im.crop(crop).convert("RGBa").resize(size, Image.LANCZOS).convert("RGBA").save(os.path.join(OUT, f"chard_guard_move_{leaves}_{i}.png"))
