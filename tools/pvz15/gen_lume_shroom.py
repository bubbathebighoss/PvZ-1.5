"""v4.46: cuts Bubba's Lume-shroom out of its two pictures for mod-art/: awake (an animated picture on dark stone, 12 frames,
with a new soft glow behind) and asleep (a screenshot on the roof, the Z's taken out since the game draws its own).
Run: python tools/pvz15/gen_lume_shroom.py, then gen_modart.py"""
import os
from collections import deque
from PIL import Image, ImageChops, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
FRAMES = 12
WIDE = 78         # the cap's width in the game
PAD = 10          # room around the picture for the glow


def light(p):
    return (p[0] * 3 + p[1] * 5 + p[2] * 2) / 10


def fill(open_at, seeds):
    """Every pixel joined to the seeds where open_at is true."""
    done, todo = set(seeds), deque(seeds)
    while todo:
        x, y = todo.popleft()
        for n in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if n not in done and open_at(*n):
                done.add(n)
                todo.append(n)
    return done


def to_mask(size, points):
    mask = Image.new("L", size, 0)
    m = mask.load()
    for x, y in points:
        m[x, y] = 255
    return mask


def close_holes(mask):
    w, h = mask.size
    m = mask.load()
    outside = fill(lambda x, y: 0 <= x < w and 0 <= y < h and m[x, y] == 0, [(0, 0)])
    return ImageChops.invert(to_mask(mask.size, outside))


def inside(im, seeds, dark, line, box, own=lambda p: True):
    """What the black outline around the seeds shuts in, and the outline itself (line = how thick it is).
    own: is this one of its own colors, not the ground's? (the feet have no outline of their own)"""
    px = im.load()

    def open_at(x, y):
        return box[0] <= x < box[2] and box[1] <= y < box[3] and light(px[x, y]) > dark and own(px[x, y])

    mask = close_holes(to_mask(im.size, fill(open_at, seeds)))
    fat = mask.filter(ImageFilter.MaxFilter(line * 2 + 1))
    f, m = fat.load(), mask.load()
    for y in range(im.height):
        for x in range(im.width):
            if f[x, y] and not m[x, y] and light(px[x, y]) <= dark + 14:
                m[x, y] = 255
    return close_holes(mask)


def cap_top(im, x):
    """The first row under the outline of the cap's top, straight down column x."""
    px = im.load()
    y = 40
    while light(px[x, y]) < 170:
        y += 1
    return y


def finish(im, mask, left, right, bottom, glow):
    """Crops to the cap's width, the feet at the bottom, scales it to the game's size and puts the glow behind."""
    scale = WIDE / (right - left)
    top = mask.getbbox()[1]
    pic = im.convert("RGBA")
    pic.putalpha(mask)
    pic = pic.crop((left, top, right, bottom)).convert("RGBa")
    pic = pic.resize((WIDE, round(pic.height * scale)), Image.LANCZOS).convert("RGBA")
    res = Image.new("RGBA", (WIDE + PAD * 2, pic.height + PAD * 2), (0, 0, 0, 0))
    if glow:
        shape = Image.new("L", res.size, 0)
        shape.paste(pic.getchannel("A"), (PAD, PAD))
        soft = shape.filter(ImageFilter.GaussianBlur(5)).point(lambda a: int(a * 0.75))
        res = Image.new("RGBA", res.size, (255, 236, 150, 0))
        res.putalpha(soft)
    res.alpha_composite(pic, (PAD, PAD))
    return res


awake = Image.open(os.path.join(HERE, "lume_shroom_original.webp"))
frames = []
for i in range(FRAMES):
    awake.seek(i * awake.n_frames // FRAMES)
    im = awake.convert("RGB")
    top = cap_top(im, 92)
    for dark in range(34, 64, 3):   # a small gap in the outline lets the stone in: call more of it dark until it's shut
        cap = inside(im, [(92, top + 6)], dark, 2, (54, 38, 142, 112))
        if cap.getbbox()[3] < top + 45:
            break
    body = inside(im, [(90, top + 45)], 34, 2, (54, 38, 142, 112), lambda p: p[1] > 75 and p[1] > p[0] * 0.66 and p[1] > p[2] * 0.66)
    both = ImageChops.lighter(cap, body)
    # the little lantern hanging off the cap: its dark lines, and what they shut in
    px = im.load()
    x0, y0, x1, y1 = 69, top + 27, 79, top + 52
    lines = [(x, y) for x in range(x0, x1) for y in range(y0, y1) if light(px[x, y]) < 40 and (y > top + 38 or 72 <= x <= 76)]
    charm = to_mask(im.size, lines)
    shut = close_holes(charm.filter(ImageFilter.MaxFilter(3))).filter(ImageFilter.MinFilter(3))   # small gaps in its lines
    charm = ImageChops.lighter(charm, shut)
    both = ImageChops.lighter(both, charm)
    frames.append((Image.blend(im, im.filter(ImageFilter.GaussianBlur(0.8)), 0.6), both))
boxes = [m.getbbox() for _, m in frames]
left, right, bottom = min(b[0] for b in boxes), max(b[2] for b in boxes), max(b[3] for b in boxes)
for i, (im, mask) in enumerate(frames):
    finish(im, mask, left, right, bottom, True).save(os.path.join(OUT, f"lume_shroom_{i}.png"))

im = Image.open(os.path.join(HERE, "lume_shroom_asleep_original.webp")).convert("RGB")
mask = ImageChops.lighter(inside(im, [(110, 70), (110, 105)], 30, 4, (44, 40, 208, 176)), inside(im, [(105, 135)], 30, 4, (44, 40, 208, 176), lambda p: p[2] > p[0] * 0.42))
px = im.load()
charm = [(x, y) for x in range(66, 86) for y in range(96, 138) if light(px[x, y]) < 75 and px[x, y][0] < 100]
mask = ImageChops.lighter(mask, close_holes(to_mask(im.size, charm)))
# the Z on the cap: painted over from its edges
todo = {(x, y) for x in range(134, 160) for y in range(64, 94)
        if any(light(px[x + dx, y + dy]) > 150 for dx in range(-3, 4) for dy in range(-3, 4))}
while todo:
    ready = {}
    for x, y in todo:
        near = [px[n] for n in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1), (x + 1, y + 1), (x - 1, y - 1)) if n not in todo]
        if len(near) >= 2:
            ready[x, y] = tuple(sum(c) // len(near) for c in zip(*near))
    for at, color in ready.items():
        px[at] = color
    todo -= set(ready)
box = mask.getbbox()
finish(im, mask, box[0], box[2], box[3], False).save(os.path.join(OUT, "lume_shroom_asleep.png"))

# the light on the lawn around him: white in the middle, gone at the edge (drawn big and see-through, tinted in the code)
SIZE = 128
glow = Image.new("RGBA", (SIZE, SIZE), (255, 255, 255, 0))
g = glow.load()
for y in range(SIZE):
    for x in range(SIZE):
        far = min(1.0, (((x + 0.5) / SIZE * 2 - 1) ** 2 + ((y + 0.5) / SIZE * 2 - 1) ** 2) ** 0.5)
        g[x, y] = (255, 255, 255, int(255 * (1 - far * far) ** 1.2))
glow.save(os.path.join(OUT, "lume_light.png"))
