"""v4.56: Bubba's Mortar-shroom, cut off his lawns and cleaned of the GIF's dots:
mod-art/mortar_shroom_0..11.png (awake), mortar_shroom_shoot_0..1.png (ducking before a shot, stretched after it),
mortar_shroom_asleep.png (the Zs painted over: the game draws its own) and mortar_shroom.png (the seed packet).
Run: python tools/pvz15/gen_mortar_shroom.py, then gen_modart.py"""
import os
import numpy as np
from PIL import Image, ImageFilter
from gen_pult_shroom import finish, grow, pieces

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
BOX = (50, 38, 140, 112)        # where he stands in the awake picture
FRAMES = 12
WIDE = 86                       # how wide he is on the lawn


def holes_closed(m):
    """everything the outline shuts in"""
    out = np.zeros_like(m)
    h, w = m.shape
    todo = [(y, x) for y in range(h) for x in range(w) if (y in (0, h - 1) or x in (0, w - 1)) and not m[y, x]]
    for y, x in todo:
        out[y, x] = True
    while todo:
        y, x = todo.pop()
        for ny, nx in ((y + 1, x), (y - 1, x), (y, x + 1), (y, x - 1)):
            if 0 <= ny < h and 0 <= nx < w and not m[ny, nx] and not out[ny, nx]:
                out[ny, nx] = True
                todo.append((ny, nx))
    return ~out


def biggest(m, smallest):
    keep = np.zeros_like(m)
    for p in pieces(m):
        if len(p) >= smallest:
            for y, x in p:
                keep[y, x] = True
    return keep


def picture(rgb, body, blur):
    ring = grow(body)
    px = np.zeros(body.shape + (4,), np.uint8)
    px[..., :3] = (16, 4, 20)
    px[ring, 3] = 255
    px[body, :3] = np.asarray(rgb.filter(ImageFilter.GaussianBlur(blur)))[body]
    return Image.fromarray(px)


def awake(frame):
    im = frame.convert("RGB").crop(BOX)
    soft = np.asarray(im.filter(ImageFilter.GaussianBlur(0.9))).astype(int)
    r, g = soft[..., 0], soft[..., 1]
    ink = (r - g > 14) | (r > 95)                     # purple cap, pale stem; the night lawn is green and blue
    body = holes_closed(~grow(~grow(biggest(ink, 25), 2), 2))
    return picture(im, body, 0.65)


def asleep():
    im = Image.open(os.path.join(HERE, "mortar_shroom_asleep_original.webp")).convert("RGB")
    a = np.asarray(im).astype(int).copy()
    # the big Z over the hole in his cap: that corner comes from the awake picture, where he is the same mushroom
    src = Image.open(os.path.join(HERE, "mortar_shroom_original.webp"))
    src.seek(0)
    other = src.convert("RGB").filter(ImageFilter.GaussianBlur(0.65)).crop(BOX)
    spot = (slice(27, 47), slice(58, 77))
    good = np.ones((20, 19), bool)
    good[:, :] = ~grow(a[spot].min(axis=2) > 95, 2)
    best = None
    for wide in range(84, 100):
        for tall in range(68, 86):
            o = np.asarray(other.resize((wide, tall), Image.LANCZOS)).astype(int)
            for dy in range(6, 24):
                for dx in range(4, 22):
                    piece = o[27 - dy + 0:47 - dy, 58 - dx:77 - dx] if 27 - dy >= 0 else None
                    if piece is None or piece.shape != a[spot].shape:
                        continue
                    miss = np.abs(piece - a[spot]).sum(axis=2)[good].mean()
                    if best is None or miss < best[0]:
                        best = (miss, piece.copy(), wide, tall, dx, dy)
    print("Z patch", best[0], best[2:])
    a[spot][~good] = best[1][~good]
    im = Image.fromarray(a.astype(np.uint8))
    r, g, b = a[..., 0], a[..., 1], a[..., 2]
    lawn = (g - r > 28) & (g - b > 28)
    ink = ~lawn & ((r > 60) | (r - g > 8))
    ink[:21] = False                                  # the little Z above him
    body = holes_closed(~grow(~grow(biggest(ink, 40)), 1))
    return picture(im, body, 0.4)


def main():
    src = Image.open(os.path.join(HERE, "mortar_shroom_original.webp"))
    stills = []
    for i in range(FRAMES):
        src.seek(i * src.n_frames // FRAMES)
        stills.append(awake(src))
    boxes = [im.getbbox() for im in stills]
    box = (min(b[0] for b in boxes), min(b[1] for b in boxes), max(b[2] for b in boxes), max(b[3] for b in boxes))
    scale = WIDE / (box[2] - box[0])
    stills = [finish(im.crop(box), (WIDE, round((box[3] - box[1]) * scale))) for im in stills]
    for i, im in enumerate(stills):
        im.save(os.path.join(OUT, f"mortar_shroom_{i}.png"))
    first = stills[0].crop(stills[0].getbbox())
    first.save(os.path.join(OUT, "mortar_shroom.png"))
    for i, (wide, tall) in enumerate(((1.08, 0.84), (0.94, 1.12))):
        finish(first, (round(first.width * wide), round(first.height * tall))).save(os.path.join(OUT, f"mortar_shroom_shoot_{i}.png"))
    im = asleep()
    im = im.crop(im.getbbox())
    im = finish(im, (WIDE + 2, round(im.height * (WIDE + 2) / im.width)))
    im.save(os.path.join(OUT, "mortar_shroom_asleep.png"))
    print(stills[0].size, first.size, im.size)


if __name__ == "__main__":
    main()
