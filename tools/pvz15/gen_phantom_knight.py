"""v4.63: cuts Bubba's Phantom Knight (a gif on a day lawn) and his ghost (a night lawn) out for mod-art/:
phantom_knight_<pieces lost>_<frame>.png (0 = all his armor, 1 = no culet, 2 = no helmet either), the pieces a Magnet-shroom pulls off
(phantom_culet, phantom_helmet, phantom_cuirass) and phantom_ghost.png.
Run: python tools/pvz15/gen_phantom_knight.py, then gen_modart.py"""
import os
import numpy as np
from PIL import Image, ImageDraw, ImageFilter
from gen_pult_shroom import finish, pieces

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
FRAMES = 12
SCALE = 0.84
GHOST_SCALE = 0.8
# traced on the first frame; followed through the others
HELMET = [(44, 0), (100, 0), (95, 30), (94.5, 44), (90, 52), (83, 59.5), (74, 62.5), (66, 60.5), (59, 55.5), (54, 50), (50, 44), (44, 40)]
CULET = [(66, 107), (80, 97), (87, 102), (94, 103), (101.5, 101), (107, 92), (112, 81), (118, 78), (130, 90), (130, 125), (66, 125)]


def cut(im):
    soft = np.asarray(im.filter(ImageFilter.GaussianBlur(0.9))).astype(int)
    r, g, b = soft[..., 0], soft[..., 1], soft[..., 2]
    armor = g <= np.maximum(r, b) * 1.3 + 6
    armor[:, :2] = armor[:, -2:] = False
    armor[-3:] = False
    keep = np.zeros_like(armor)
    for p in pieces(armor):
        if len(p) >= 30 and max(y for y, _ in p) > 3:
            for y, x in p:
                keep[y, x] = True
    for hole in pieces(~keep):
        if len(hole) < 10:
            for y, x in hole:
                keep[y, x] = True
    a = np.asarray(im.filter(ImageFilter.GaussianBlur(0.65))).astype(int).copy()
    a[..., 1] = np.minimum(a[..., 1], np.maximum(a[..., 0], a[..., 2]))      # no green light on his edge
    res = Image.fromarray(a.astype(np.uint8)).convert("RGBA")
    res.putalpha(Image.fromarray((keep * 255).astype(np.uint8)))
    return res


def poly(size, points, move=(0, 0)):
    m = Image.new("L", (size[0] * 4, size[1] * 4), 0)
    ImageDraw.Draw(m).polygon([((x + move[0]) * 4, (y + move[1]) * 4) for x, y in points], fill=255)
    return np.asarray(m.resize(size, Image.BOX)) > 127


def follow(first, frame, mask):
    """how far the piece under mask moved between the two pictures"""
    ys, xs = np.nonzero(mask)
    best = None
    for dy in range(-12, 13):
        for dx in range(-12, 13):
            y, x = ys + dy, xs + dx
            ok = (y >= 0) & (y < frame.shape[0]) & (x >= 0) & (x < frame.shape[1])
            err = np.abs(frame[y[ok], x[ok]] - first[ys[ok], xs[ok]]).mean() + (~ok).mean() * 40
            if best is None or err < best[0]:
                best = (err, dx, dy)
    return best[1:]


def without(im, *masks):
    a = np.asarray(im).copy()
    for m in masks:
        a[m, 3] = 0
    keep = np.zeros(a.shape[:2], bool)
    for p in pieces(a[..., 3] > 0):
        if len(p) >= 25:                              # no crumbs of a piece that's gone
            for y, x in p:
                keep[y, x] = True
    a[~keep, 3] = 0
    return Image.fromarray(a)


def only(im, mask):
    a = np.asarray(im).copy()
    a[~mask, 3] = 0
    res = Image.fromarray(a)
    return res.crop(res.getbbox())


def small(im, scale=SCALE):
    return finish(im, (round(im.width * scale), round(im.height * scale)))


def knight():
    gif = Image.open(os.path.join(HERE, "phantom_knight_original.gif"))
    size = gif.size
    pad = 12                                          # his plume touches the top of the picture
    cuts, gray = [], []
    for i in range(FRAMES):
        gif.seek(i * gif.n_frames // FRAMES)
        big = Image.new("RGB", (size[0], size[1] + pad), (0, 200, 0))
        big.paste(gif.convert("RGB").crop((0, 2, size[0], size[1])), (0, pad))
        cuts.append(cut(big))
        gray.append(np.asarray(big.convert("L").filter(ImageFilter.GaussianBlur(1))).astype(int))
    size = cuts[0].size
    up = [(x, y + pad - 2) for x, y in HELMET]
    down = [(x, y + pad - 2) for x, y in CULET]
    states = [[], [], []]
    first_h, first_c = poly(size, up), poly(size, down)
    body = np.asarray(cuts[0])[..., 3] > 0
    for i, c in enumerate(cuts):
        h = poly(size, up, follow(gray[0], gray[i], first_h & body))
        k = poly(size, down, follow(gray[0], gray[i], first_c & body))
        main = np.zeros(body.shape, bool)             # not his knees
        for y, x in max(pieces(np.asarray(c)[..., 3] > 0), key=len):
            main[y, x] = True
        k &= main
        states[0].append(c)
        states[1].append(without(c, k))
        states[2].append(without(c, k, h))
        if i == 0:
            small(only(c, h)).save(os.path.join(OUT, "phantom_helmet.png"))
            small(only(c, k)).save(os.path.join(OUT, "phantom_culet.png"))
            chest = np.zeros(body.shape, bool)
            for y, x in max(pieces(np.asarray(states[2][0])[..., 3] > 0), key=len):
                chest[y, x] = True
            small(only(c, chest)).save(os.path.join(OUT, "phantom_cuirass.png"))
    b = [c.getbbox() for c in cuts]
    box = (min(x[0] for x in b), min(x[1] for x in b), max(x[2] for x in b), max(x[3] for x in b))
    for s, frames in enumerate(states):
        for i, c in enumerate(frames):
            small(c.crop(box)).save(os.path.join(OUT, f"phantom_knight_{s}_{i}.png"))
    print("knight", box)


def ghost():
    im = Image.open(os.path.join(HERE, "phantom_ghost_original.webp")).convert("RGB")
    a = np.asarray(im).astype(int)
    light = a[..., 1] > 84
    him = np.zeros_like(light)
    for y, x in max(pieces(light), key=len):
        him[y, x] = True
    for hole in pieces(~him):
        if len(hole) < 260:                           # his mouth and the shadows of his coat
            for y, x in hole:
                him[y, x] = True
    mask = Image.fromarray((him * 255).astype(np.uint8)).filter(ImageFilter.MaxFilter(3)).filter(ImageFilter.GaussianBlur(0.6))
    res = im.convert("RGBA")
    res.putalpha(mask)
    res = small(res.crop(res.getbbox()), GHOST_SCALE)
    res.save(os.path.join(OUT, "phantom_ghost.png"))
    print("ghost", res.size)


if __name__ == "__main__":
    knight()
    ghost()
