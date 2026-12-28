"""v4.50: cuts Bubba's Vampire Zombie (an animated webp on a night lawn) out of the grass for mod-art/: vampire_0..9.
Run: python tools/pvz15/gen_vampire.py, then gen_modart.py"""
import os
from collections import deque
from PIL import Image, ImageFilter
HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, '..', '..', 'mod-art')
FRAMES = 10

def pieces(on, w, h):
    seen, out = set(), []
    for y in range(h):
        for x in range(w):
            if not on[y][x] or (x, y) in seen: continue
            q, p = deque([(x, y)]), []
            seen.add((x, y))
            while q:
                a, b = q.popleft(); p.append((a, b))
                for n in ((a+1, b), (a-1, b), (a, b+1), (a, b-1)):
                    if 0 <= n[0] < w and 0 <= n[1] < h and n not in seen and on[n[1]][n[0]]:
                        seen.add(n); q.append(n)
            out.append(p)
    return sorted(out, key=len, reverse=True)

def cut(im):
    w, h = im.size
    soft = im.filter(ImageFilter.GaussianBlur(1.1)).load()
    def grass(x, y):
        if x < 2 or x > w-3 or y < 3 or y > h-4: return True
        r, g, b = soft[x, y]
        if g > 36 and g > r * 1.9 and b > r * 1.7: return True
        return y > 140 and g > r * 1.9 and g > 13          # his shadow on the grass
    him = [[not grass(x, y) for x in range(w)] for y in range(h)]
    mask = Image.new('L', (w, h), 0); m = mask.load()
    for x, y in pieces(him, w, h)[0]: m[x, y] = 255
    for hole in pieces([[m[x, y] == 0 for x in range(w)] for y in range(h)], w, h)[1:]:
        if len(hole) < 25:
            for x, y in hole: m[x, y] = 255
    mask = mask.filter(ImageFilter.MedianFilter(5))
    res = Image.blend(im, im.filter(ImageFilter.GaussianBlur(0.9)), 0.75)
    p = res.load()
    for y in range(h):
        for x in range(w):
            r, g, b = p[x, y]
            if g > r * 1.5 and g > 30: p[x, y] = (r, int(r * 1.3), min(b, int(r * 1.9)))   # no teal light on his edge
    res = res.convert('RGBA'); res.putalpha(mask)
    return res

gif = Image.open(os.path.join(HERE, 'vampire_original.webp'))
cuts = []
for i in range(FRAMES):
    gif.seek(i * gif.n_frames // FRAMES); cuts.append(cut(gif.convert('RGB')))
b = [c.getbbox() for c in cuts]
l, t, r, d = min(x[0] for x in b), min(x[1] for x in b), max(x[2] for x in b), max(x[3] for x in b)
print(l, t, r, d)
for i, c in enumerate(cuts): c.crop((l, t, r, d)).save(os.path.join(OUT, f'vampire_{i}.png'))
