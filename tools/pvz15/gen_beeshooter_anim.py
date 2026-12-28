"""v4.42: cuts Bubba's moving Beeshooter (an animated gif on a lawn) out of the grass: mod-art/beeshooter_move_0..11.
Run: python tools/pvz15/gen_beeshooter_anim.py, then gen_modart.py"""
import os
from collections import deque
from PIL import Image, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
FRAMES = 12
TALL = 84        # like the still picture


def plant(p):
    """A blurred pixel of him: yellow / brown, black, or the leaves' yellower green (the grass is bluish)"""
    r, g, b = p
    return r > g * 0.75 or max(p) < 42 or (b < g * 0.36 and g > 60)


def pieces(mask, w, h, want):
    seen = [[False] * w for _ in range(h)]
    for y in range(h):
        for x in range(w):
            if seen[y][x] or mask[y][x] != want:
                continue
            piece, todo = [], deque([(x, y)])
            seen[y][x] = True
            while todo:
                cx, cy = todo.popleft()
                piece.append((cx, cy))
                for nx, ny in ((cx + 1, cy), (cx - 1, cy), (cx, cy + 1), (cx, cy - 1)):
                    if 0 <= nx < w and 0 <= ny < h and not seen[ny][nx] and mask[ny][nx] == want:
                        seen[ny][nx] = True
                        todo.append((nx, ny))
            yield piece


def cut(im):
    w, h = im.size
    soft = im.filter(ImageFilter.GaussianBlur(1.1)).load()
    raw = im.load()
    core = [[plant(soft[x, y]) and 55 < x < 150 and 30 < y < 116 for x in range(w)] for y in range(h)]
    core_pic = Image.new("L", (w, h), 0)
    c = core_pic.load()
    for piece in pieces(core, w, h, True):
        if len(piece) > 40 and any(x > 72 and y > 40 for x, y in piece):
            for x, y in piece:
                c[x, y] = 255
    head = (80, 0, w, 62)   # no hairs of hedge on his head (his thorn and stem are thin too, so not there)
    core_pic.paste(core_pic.filter(ImageFilter.MinFilter(3)).filter(ImageFilter.MaxFilter(3)).crop(head), head)
    near = core_pic.filter(ImageFilter.MaxFilter(3)).load()
    c = core_pic.load()
    mask = [[c[x, y] > 0 or (near[x, y] > 0 and raw[x, y][2] < 40 and max(raw[x, y]) < 80) for x in range(w)] for y in range(h)]
    for hole in pieces(mask, w, h, False):
        if len(hole) < 14:
            for x, y in hole:
                mask[y][x] = True
    alpha = Image.new("L", (w, h), 0)
    a = alpha.load()
    for piece in pieces(mask, w, h, True):
        if len(piece) > 60:
            for x, y in piece:
                a[x, y] = 255
    res = im.filter(ImageFilter.GaussianBlur(0.6)).convert("RGBA")   # the gif's checkered dots
    res.putalpha(alpha)
    return res


if __name__ == "__main__":
    gif = Image.open(os.path.join(HERE, "beeshooter_anim_original.gif"))
    cuts = []
    for i in range(FRAMES):
        gif.seek(i * gif.n_frames // FRAMES)
        cuts.append(cut(gif.convert("RGB")))
    boxes = [c.getbbox() for c in cuts]
    box = (min(b[0] for b in boxes), min(b[1] for b in boxes), max(b[2] for b in boxes), max(b[3] for b in boxes))
    scale = TALL / (box[3] - box[1])
    print(box, scale)
    for i, c in enumerate(cuts):
        pic = c.crop(box).convert("RGBa").resize((round((box[2] - box[0]) * scale), TALL), Image.LANCZOS).convert("RGBA")
        pic.save(os.path.join(OUT, f"beeshooter_move_{i}.png"))
