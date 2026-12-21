# PvZ 1.5 (v3.25): cuts the teal card background off Bubba's Electric Cattail icon
# (tools/pvz15/electric_cattail_original.webp -> a transparent picture). Used by gen_electric_cattail.py.
from PIL import Image
import numpy as np
from collections import deque

def cut(path):
    im = Image.open(path).convert('RGBA')
    a = np.array(im).astype(int)
    r, g, b, al = a[..., 0], a[..., 1], a[..., 2], a[..., 3]
    bg = ((g > 140) & (r < 110) & (b > 110) & (b < 190) & (g - b > 15)) | (al < 20)
    H, W = bg.shape
    seen = np.zeros_like(bg)
    q = deque()
    for x in range(W):
        for y in (0, H - 1):
            if bg[y, x]:
                seen[y, x] = 1; q.append((y, x))
    for y in range(H):
        for x in (0, W - 1):
            if bg[y, x] and not seen[y, x]:
                seen[y, x] = 1; q.append((y, x))
    while q:
        y, x = q.popleft()
        for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            ny, nx = y + dy, x + dx
            if 0 <= ny < H and 0 <= nx < W and bg[ny, nx] and not seen[ny, nx]:
                seen[ny, nx] = 1; q.append((ny, nx))
    # pockets of background shut in between the tail and the head (above the leaves, whose insides are teal too)
    pockets = bg.copy()
    pockets[int(H * 0.70):, :] = False
    out = np.array(im)
    out[seen.astype(bool) | pockets, 3] = 0
    o = Image.fromarray(out)
    return o.crop(o.getbbox())
