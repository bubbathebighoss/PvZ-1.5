"""v4.40: cuts Bubba's Leaf Blower Zombie (an animated gif on a lawn) out of the grass, 9 frames for mod-art/.
Run: python tools/pvz15/gen_leaf_blower.py, then gen_modart.py"""
import os
from collections import deque
from PIL import Image, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
FRAMES = 9
BODY_X = 108     # the middle of his body, which goes in the middle of the picture
TALL = 128       # height in the game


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


gif = Image.open(os.path.join(HERE, "leaf_blower_original.gif"))
cuts = []
for i in range(FRAMES):
    gif.seek(i * gif.n_frames // FRAMES)
    cuts.append(cut(gif.convert("RGBA")))
boxes = [c.getbbox() for c in cuts]
left, top, right, bottom = min(b[0] for b in boxes), min(b[1] for b in boxes), max(b[2] for b in boxes), max(b[3] for b in boxes)
half = max(BODY_X - left, right - BODY_X)
scale = TALL / (bottom - top)
for i, c in enumerate(cuts):
    pic = Image.new("RGBA", (half * 2, bottom - top), (0, 0, 0, 0))
    pic.paste(c, (half - BODY_X, -top))
    pic = pic.convert("RGBa").resize((round(pic.width * scale), TALL), Image.LANCZOS).convert("RGBA")
    pic.save(os.path.join(OUT, f"leaf_blower_{i}.png"))
