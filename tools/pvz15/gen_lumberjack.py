"""v4.42: cuts Bubba's Lumberjack Zombie (an animated gif on a lawn) out of the grass for mod-art/.
lumberjack_0..8: with his log. lumberjack_axe_0..8: the same frames without the log, the axe in his hand instead of on his
back. lumberjack_swing_0..5: the axe swing. lumberjack_log: the log on the lawn. All made from the same picture.
Run: python tools/pvz15/gen_lumberjack.py, then gen_modart.py"""
import os
from collections import deque
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
FRAMES = 9
BODY_X = 108     # the middle of his body, which goes in the middle of the picture
TOP, BOTTOM = 2, 170
SCALE = 0.92     # about 128 tall in the game, feet to hat
FACE = (56, 52, 92, 82)            # frame 0: found again in every frame, since his head, log and axe sway together
LOG = [(0, 25), (58, 25), (59, 46), (57, 51), (54, 58), (54, 68), (62, 75), (62, 84), (57, 86), (57, 100), (0, 110)]
BACK_AXE = [(98, 20), (150, 20), (150, 66), (128, 66), (126, 61), (107, 61), (103, 59), (97, 38)]
AXE_HEAD = [(98, 39), (116, 26), (124, 34), (131, 46), (130, 61), (116, 57), (104, 60)]
GRIP = (60, 89)                    # the end of his sleeve


def grass(p):
    r, g, b = p[:3]
    return g > 40 and g > r * 1.45 and g > b * 1.45


def cut(im):
    w, h = im.size
    px = im.load()
    out = [[False] * w for _ in range(h)]
    q = deque((x, y) for x in range(w) for y in range(h) if x in (0, w - 1) or y < 4 or y > h - 5)
    for x, y in q:
        out[y][x] = True
    while q:
        x, y = q.popleft()
        for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= nx < w and 0 <= ny < h and not out[ny][nx] and grass(px[nx, ny]):
                out[ny][nx] = True
                q.append((nx, ny))
    # patches of grass shut in between his arms and legs, too
    seen = [[False] * w for _ in range(h)]
    for y in range(h):
        for x in range(w):
            if out[y][x] or seen[y][x] or not grass(px[x, y]):
                continue
            patch, todo = [], [(x, y)]
            seen[y][x] = True
            while todo:
                cx, cy = todo.pop()
                patch.append((cx, cy))
                for nx, ny in ((cx + 1, cy), (cx - 1, cy), (cx, cy + 1), (cx, cy - 1)):
                    if 0 <= nx < w and 0 <= ny < h and not seen[ny][nx] and not out[ny][nx] and grass(px[nx, ny]):
                        seen[ny][nx] = True
                        todo.append((nx, ny))
            if len(patch) >= 12:
                for cx, cy in patch:
                    out[cy][cx] = True
    # only the biggest piece is him
    label = [[0] * w for _ in range(h)]
    best = []
    for y in range(h):
        for x in range(w):
            if out[y][x] or label[y][x]:
                continue
            piece, todo = [], [(x, y)]
            label[y][x] = 1
            while todo:
                cx, cy = todo.pop()
                piece.append((cx, cy))
                for nx, ny in ((cx + 1, cy), (cx - 1, cy), (cx, cy + 1), (cx, cy - 1)):
                    if 0 <= nx < w and 0 <= ny < h and not label[ny][nx] and not out[ny][nx]:
                        label[ny][nx] = 1
                        todo.append((nx, ny))
            if len(piece) > len(best):
                best = piece
    mask = Image.new("L", (w, h), 0)
    m = mask.load()
    for x, y in best:
        m[x, y] = 255
    res = im.copy()
    res.putalpha(mask)
    return res


def sway(first, im):
    """How far his head moved since frame 0"""
    a = first.crop(FACE).convert("L").tobytes()
    best = None
    for dy in range(-8, 9):
        for dx in range(-12, 13):
            b = im.crop((FACE[0] + dx, FACE[1] + dy, FACE[2] + dx, FACE[3] + dy)).convert("L").tobytes()
            d = sum(abs(p - q) for p, q in zip(a, b))
            if best is None or d < best[0]:
                best = (d, dx, dy)
    return best[1], best[2]


def moved(poly, by):
    return [(x + by[0], y + by[1]) for x, y in poly]


def region(im, poly, keep):
    """Only the polygon (keep), or everything but it"""
    mask = Image.new("L", im.size, 0 if keep else 255)
    ImageDraw.Draw(mask).polygon(poly, fill=255 if keep else 0)
    res = Image.new("RGBA", im.size, (0, 0, 0, 0))
    res.paste(im, (0, 0), mask)
    return res


def make_axe(im):
    """The axe from his back on a long handle, blade up, facing left; held at (60, 84) of a 120 x 120 picture"""
    head = region(im, AXE_HEAD, True).crop((97, 25, 133, 63)).transpose(Image.FLIP_LEFT_RIGHT)
    axe = Image.new("RGBA", (120, 120), (0, 0, 0, 0))
    d = ImageDraw.Draw(axe)
    d.rectangle((56, 22, 63, 94), fill=(25, 14, 8, 255))
    d.rectangle((58, 24, 61, 92), fill=(122, 78, 40, 255))
    axe.alpha_composite(head, (27, 22))
    return axe


def with_axe(body, axe, angle, grip):
    turned = axe.rotate(angle, resample=Image.BICUBIC, center=(60, 84))
    big = Image.new("RGBA", (body.width + 160, body.height + 160), (0, 0, 0, 0))
    big.alpha_composite(body, (80, 80))
    big.alpha_composite(turned, (80 + grip[0] - 60, 80 + grip[1] - 84))
    d = ImageDraw.Draw(big)   # his fingers around the handle
    for i in range(3):
        x, y = 80 + grip[0] - 6, 80 + grip[1] - 6 + i * 4
        d.ellipse((x, y, x + 11, y + 5), fill=(122, 132, 104, 255), outline=(25, 28, 22, 255))
    return big


def save(im, name):
    # im is the gif's size plus 80 on every side; BODY_X goes in the middle
    half = BODY_X + 24
    pic = im.crop((80 + BODY_X - half, 80 + TOP - 30, 80 + BODY_X + half, 80 + BOTTOM))
    pic = pic.convert("RGBa").resize((round(pic.width * SCALE), round(pic.height * SCALE)), Image.LANCZOS).convert("RGBA")
    pic.save(os.path.join(OUT, name + ".png"))


gif = Image.open(os.path.join(HERE, "lumberjack_original.gif"))
frames = []
for i in range(FRAMES):
    gif.seek(i * gif.n_frames // FRAMES)
    frames.append(gif.convert("RGBA"))
cuts = [cut(f) for f in frames]
axe = make_axe(cuts[0])
for i, c in enumerate(cuts):
    by = sway(frames[0], frames[i])
    big = Image.new("RGBA", (c.width + 160, c.height + 160), (0, 0, 0, 0))
    big.alpha_composite(c, (80, 80))
    save(big, f"lumberjack_{i}")
    bare = region(region(c, moved(LOG, by), False), moved(BACK_AXE, by), False)
    save(with_axe(bare, axe, 12, (GRIP[0] + by[0], GRIP[1] + by[1])), f"lumberjack_axe_{i}")
    if i == 0:
        for n, angle in enumerate((-15, -45, -70, 20, 75, 95)):
            save(with_axe(bare, axe, angle, GRIP), f"lumberjack_swing_{n}")
log = region(cuts[0], LOG, True)
log = log.crop(log.getbbox())
log = log.convert("RGBa").resize((round(log.width * 1.9), round(log.height * 1.5)), Image.LANCZOS).convert("RGBA")
log.save(os.path.join(OUT, "lumberjack_log.png"))
