"""Bubba's Giga Dancer (GigaDancer.h): giga_dancer_original.png taken apart (head, neck, body) and put together again as a
12 picture dance: his hips swing, his knees bend, his front foot taps and his head nods.
giga_dancer_0..11, the same without his head (giga_dancer_bare_*), giga_dancer_call (leaning back to call his dancers) and
giga_dancer_head (the one that falls off).
Run: python tools/pvz15/gen_giga_dancer.py, then gen_modart.py. (A new picture needs new file names.)"""
import math
import os
import numpy as np
from PIL import Image, ImageDraw, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
PAD_X, PAD_Y = 24, 14                 # room for him to move in
HEIGHT = 186                          # of the whole canvas in the game (he is about 167 himself)
FRAMES = 12

src = Image.open(os.path.join(HERE, "giga_dancer_original.png")).convert("RGBA")
art = Image.new("RGBA", (src.width + 2 * PAD_X, src.height + 2 * PAD_Y))
art.paste(src, (PAD_X, PAD_Y))
W, H = art.size


def poly_mask(points):
    m = Image.new("L", (W * 4, H * 4))
    ImageDraw.Draw(m).polygon([((x + PAD_X) * 4, (y + PAD_Y) * 4) for x, y in points], fill=255)
    return np.asarray(m.resize((W, H), Image.LANCZOS), float) / 255


# spots on the original picture. The head stops at his chin, along the hand he holds in front of it and his collar
HEAD = [(0, 0), (199, 0), (199, 110), (160, 101), (146, 101), (140, 105), (121, 116), (119, 116), (94, 116), (88, 109),
        (76, 104), (69, 95), (60, 90), (0, 90)]
NECK = [(94, 116), (119, 116), (117.5, 130), (100, 129)]


def premultiplied(im):
    a = np.asarray(im, float) / 255
    a[..., :3] *= a[..., 3:]
    return a


whole = premultiplied(art)
in_head = poly_mask(HEAD)[..., None]
in_neck = poly_mask(NECK)[..., None] * (1 - in_head)
head = whole * in_head
neck = whole * in_neck
body = whole * (1 - in_head) * (1 - in_neck)
# more neck behind his chin and collar, seen when his head moves
fill = Image.new("RGBA", (W, H))
ImageDraw.Draw(fill).polygon([(x + PAD_X, y + PAD_Y) for x, y in ((97, 108), (120, 108), (120, 128), (99, 128))], fill=(104, 118, 90, 255),
                             outline=(20, 22, 16, 255))
fill = premultiplied(fill)


def over(top, bottom):
    return top + bottom * (1 - top[..., 3:])


def sample(layer, x, y):
    """the layer's color at (x, y) for every spot of the new picture"""
    x0, y0 = np.floor(x).astype(int), np.floor(y).astype(int)
    fx, fy = (x - x0)[..., None], (y - y0)[..., None]

    def at(xx, yy):
        inside = (xx >= 0) & (xx < W) & (yy >= 0) & (yy < H)
        return layer[np.clip(yy, 0, H - 1), np.clip(xx, 0, W - 1)] * inside[..., None]
    return (at(x0, y0) * (1 - fx) + at(x0 + 1, y0) * fx) * (1 - fy) + (at(x0, y0 + 1) * (1 - fx) + at(x0 + 1, y0 + 1) * fx) * fy


def smooth(v, a, b):
    t = np.clip((v - a) / (b - a), 0, 1)
    return t * t * (3 - 2 * t)


YY, XX = np.mgrid[0:H, 0:W].astype(float)
FEET = 332 + PAD_Y
HIP = 215 + PAD_Y
SHOULDER = 120 + PAD_Y


def bend(x, y, sway, squat, tap, lean):
    """where a spot of the picture goes. sway: hips to the side, squat: hips down, tap: front foot up, lean: chest back"""
    up = np.clip((FEET - y) / (FEET - HIP), 0, 1)            # 0 at his feet, 1 from his hips up
    chest = smooth(y, HIP, SHOULDER)                         # 1 from his shoulders up
    hips = up - 1.3 * chest                                  # his shoulders swing the other way, a little
    dx = sway * hips + lean * np.clip((HIP - y) / 100.0, 0, 2)
    dy = squat * up
    edge = PAD_X + 108 - 16 * smooth(y, 289 + PAD_Y, 297 + PAD_Y)   # the toe of his other shoe stays down
    front = (1 - smooth(x, edge, edge + 12)) * smooth(y, 225 + PAD_Y, 262 + PAD_Y)
    return dx, dy - tap * front


def pose(sway, squat, tap, lean, nod, with_head):
    x, y = XX, YY
    for _ in range(6):                                       # turn the bend around: which spot ends up here?
        dx, dy = bend(x, y, sway, squat, tap, lean)
        x, y = XX - dx, YY - dy
    out = sample(neck, x, y)
    if with_head:
        nx, ny = 112.0 + PAD_X, 116.0 + PAD_Y                # the head turns around his neck
        ndx, ndy = (float(v) for v in bend(np.array(nx), np.array(ny), sway, squat, tap, lean))
        c, s = math.cos(math.radians(nod)), math.sin(math.radians(nod))
        rx, ry = XX - nx - ndx, YY - ny - ndy
        out = over(sample(neck, x, y), sample(fill, x, y))
        out = over(sample(head, nx + c * rx + s * ry, ny - s * rx + c * ry), out)
    return over(sample(body, x, y), out)


def small(layer):
    a = np.clip(layer, 0, 1)
    im = Image.fromarray((a * 255).round().astype(np.uint8), "RGBa")
    im = im.resize((round(W * HEIGHT / H), HEIGHT), Image.LANCZOS).convert("RGBA")
    return im.crop((0, 0, im.width, round((FEET + 3) * HEIGHT / H)))   # his feet are the bottom of the picture


def save(im, name):
    im.save(os.path.join(OUT, name + ".png"))


for i in range(FRAMES):
    p = 2 * math.pi * i / FRAMES
    args = (18 * math.sin(p), 5 - 5 * math.cos(2 * p), 13 * max(0.0, math.sin(p)), 0, 6 * math.sin(p + 0.6))
    save(small(pose(*args, True)), f"giga_dancer_{i}")
    save(small(pose(*args, False)), f"giga_dancer_bare_{i}")
save(small(pose(-10, 3, 0, 20, 9, True)), "giga_dancer_call")
h = small(head)
save(h.crop(h.getbbox()), "giga_dancer_head")
print("canvas", small(whole).size, "feet at", round(FEET * HEIGHT / H, 1), "middle", round((110 + PAD_X) * HEIGHT / H, 1), "head", h.crop(h.getbbox()).size)
