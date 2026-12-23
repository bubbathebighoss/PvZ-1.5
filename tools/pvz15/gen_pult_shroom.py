"""v4.55: Bubba's animated Pult-shroom, cut off its night lawn, cleaned of the GIF's dots and made a bit bigger:
mod-art/pult_shroom_0..11.png (standing) and pult_shroom_throw_0..2.png (his own little cap swung over his head),
and pult_shroom.png (the first one without the empty room above it, for the seed packet).
Run: python tools/pvz15/gen_pult_shroom.py, then gen_modart.py"""
import os
import numpy as np
from PIL import Image, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
BOX = (52, 56, 118, 102)        # where he stands in the picture
FRAMES = 12
SCALE = 1.45
PAD = 26                        # room above and beside him for the throw
JOINT = (31.0, 18.5)            # where the little cap's stem meets the big cap, inside BOX


def grow(m, n=1):
    for _ in range(n):
        p = np.pad(m, 1)
        m = p[1:-1, 1:-1] | p[:-2, 1:-1] | p[2:, 1:-1] | p[1:-1, :-2] | p[1:-1, 2:]
    return m


def pieces(m):
    seen, out = np.zeros_like(m), []
    for y, x in zip(*np.nonzero(m)):
        if seen[y, x]:
            continue
        todo, piece = [(y, x)], []
        seen[y, x] = True
        while todo:
            cy, cx = todo.pop()
            piece.append((cy, cx))
            for ny in range(max(0, cy - 1), min(m.shape[0], cy + 2)):
                for nx in range(max(0, cx - 1), min(m.shape[1], cx + 2)):
                    if m[ny, nx] and not seen[ny, nx]:
                        seen[ny, nx] = True
                        todo.append((ny, nx))
        out.append(piece)
    return out


def cut(frame):
    im = frame.convert("RGB").crop(BOX)
    soft = np.asarray(im.filter(ImageFilter.GaussianBlur(0.9))).astype(int)
    r, g = soft[..., 0], soft[..., 1]
    ink = (r - g > 14) | (r > 105)                    # purple caps, pale stem; the night lawn is green and blue
    keep = np.zeros_like(ink)
    for p in pieces(ink):
        if len(p) >= 12:
            for y, x in p:
                keep[y, x] = True
    body = ~grow(~grow(keep, 2), 2)                  # small holes closed
    # the dots of the GIF smoothed, the outline drawn again in one clean line
    rgb = Image.fromarray(np.asarray(im.filter(ImageFilter.GaussianBlur(0.65))))
    out = Image.new("RGBA", im.size, (16, 4, 20, 0))
    ring = grow(body)
    px = np.asarray(out).copy()
    px[ring] = (16, 4, 20, 255)
    px[body, :3] = np.asarray(rgb)[body]
    return Image.fromarray(px)


def finish(im, size):
    return im.convert("RGBa").resize(size, Image.LANCZOS).convert("RGBA")


def padded(im):
    big = Image.new("RGBA", (im.width + PAD * 2, im.height + PAD), (0, 0, 0, 0))
    big.paste(im, (PAD, PAD))
    return big


def main():
    src = Image.open(os.path.join(HERE, "pult_shroom_original.webp"))
    stills = []
    for i in range(FRAMES):
        src.seek(i * src.n_frames // FRAMES)
        stills.append(padded(cut(src)))
    # the throw: his little cap (everything left of the joint) turned around the joint
    a = np.asarray(stills[0]).copy()
    h, w = a.shape[:2]
    yy, xx = np.mgrid[0:h, 0:w]
    jx, jy = JOINT[0] + PAD, JOINT[1] + PAD
    small = (xx <= jx) & ~((xx > jx - 7) & (yy > jy + 2))      # (not the big cap's left edge)
    cap, rest = a.copy(), a.copy()
    cap[~small] = 0
    rest[small] = 0
    for p in pieces(rest[..., 3] > 0):
        if len(p) < 20:
            for y, x in p:
                rest[y, x] = 0
    throws = []
    for angle in (45, 90, 125):
        turned = Image.fromarray(cap).resize((w * 4, h * 4), Image.BICUBIC).rotate(-angle, Image.BICUBIC, center=(jx * 4, jy * 4)).resize((w, h), Image.BOX)
        im = Image.fromarray(rest)
        im.alpha_composite(turned)
        throws.append(im)
    boxes = [im.getbbox() for im in stills + throws]
    feet = max(b[3] for b in boxes)
    top = min(b[1] for b in boxes)
    mid = (min(b[0] for b in boxes[:FRAMES]) + max(b[2] for b in boxes[:FRAMES])) // 2
    half = max(mid - min(b[0] for b in boxes), max(b[2] for b in boxes) - mid)
    for name, im in [(f"pult_shroom_{i}", s) for i, s in enumerate(stills)] + [(f"pult_shroom_throw_{i}", s) for i, s in enumerate(throws)]:
        im = im.crop((mid - half, top, mid + half, feet))
        im = finish(im, (round(im.width * SCALE), round(im.height * SCALE)))
        im.save(os.path.join(OUT, name + ".png"))
    still = Image.open(os.path.join(OUT, "pult_shroom_0.png"))
    still.crop(still.getbbox()).save(os.path.join(OUT, "pult_shroom.png"))
    print(im.size, still.getbbox())


if __name__ == "__main__":
    main()
