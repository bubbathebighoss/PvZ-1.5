# PvZ 1.5 (v4.03): Bubba's Fire Pea picture -> mod-art/fire_pea.png (white flood-filled away from the edges,
# the glow's pale rim faded out, about a Peashooter's size)
import sys
from collections import deque
from PIL import Image
src = sys.argv[1] if len(sys.argv) > 1 else "tools/pvz15/fire_pea_original.jpg"
im = Image.open(src).convert("RGBA")
w, h = im.size
px = im.load()
def pale(p): return min(p[0], p[1], p[2]) >= 232
seen = [[False] * h for _ in range(w)]
q = deque()
for x in range(w):
    for y in (0, h - 1):
        q.append((x, y))
for y in range(h):
    for x in (0, w - 1):
        q.append((x, y))
while q:
    x, y = q.popleft()
    if x < 0 or y < 0 or x >= w or y >= h or seen[x][y] or not pale(px[x, y]):
        continue
    seen[x][y] = True
    px[x, y] = (255, 255, 255, 0)
    q.extend(((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)))
# the soft glow fades into white: make its whitish pixels see-through in step, but only near the cut
# (the pale flame and highlights inside stay solid)
near = [[False] * h for _ in range(w)]
R = 6
for x in range(w):
    for y in range(h):
        if seen[x][y]:
            for dx in range(-R, R + 1):
                for dy in range(-R, R + 1):
                    if 0 <= x + dx < w and 0 <= y + dy < h:
                        near[x + dx][y + dy] = True
for x in range(w):
    for y in range(h):
        r, g, b, a = px[x, y]
        if a and near[x][y] and min(r, g, b) > 170:
            k = (min(r, g, b) - 170) / 62.0
            px[x, y] = (r, g, b, int(255 * (1 - min(1.0, k) * 0.85)))
im = im.crop(im.getbbox())
H = 80
im = im.resize((round(im.width * H / im.height), H), Image.LANCZOS)
im.save("mod-art/fire_pea.png")
print(im.size)
