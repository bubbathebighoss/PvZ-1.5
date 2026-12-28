"""v4.43: cuts Bubba's Bonk Choy (an animated gif on a lawn) out of the grass for mod-art/.
bonk_choy_0..11: standing. bonk_choy_right_0..2 and bonk_choy_left_0..2: a punch in front of him and one behind him, put
together from his picture without that fist, the fist, and a drawn arm (each a bit further out).
Run: python tools/pvz15/gen_bonk_choy.py, then gen_modart.py"""
import os
from collections import deque
from PIL import Image, ImageDraw, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
FRAMES = 12
LOOP = 32        # gif frames in one bob
TALL = 88


def cut(im):
    """Fills in from the edges and stops at his black outline"""
    w, h = im.size
    soft = im.filter(ImageFilter.GaussianBlur(0.9)).load()

    dark = im.convert("RGB").split()[1].filter(ImageFilter.MinFilter(3)).load()   # his outline, one dot wide in places

    def grass(x, y):
        if dark[x, y] < 40:
            return False
        r, g, b = soft[x, y]
        return g > 92 and r < g * 0.36

    out = [[False] * w for _ in range(h)]
    q = deque((x, y) for x in range(w) for y in range(h) if x < 40 or x > 152 or y < 6 or y > 118)
    q.extend(((68, 93), (128, 93)))   # the grass inside his arms
    for x, y in q:
        out[y][x] = True
    while q:
        x, y = q.popleft()
        for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= nx < w and 0 <= ny < h and not out[ny][nx] and grass(nx, ny):
                out[ny][nx] = True
                q.append((nx, ny))
    edge = [(x, y) for y in range(1, h - 1) for x in range(1, w - 1) if not out[y][x] and soft[x, y][1] > 80 and soft[x, y][0] < soft[x, y][1] * 0.4 and
            (out[y][x - 1] or out[y][x + 1] or out[y - 1][x] or out[y + 1][x])]
    for x, y in edge:   # the green rim that's left outside the outline
        out[y][x] = True
    alpha = Image.new("L", (w, h), 0)
    a = alpha.load()
    for y in range(h):
        for x in range(w):
            if not out[y][x]:
                a[x, y] = 255
    alpha = alpha.filter(ImageFilter.MinFilter(3)).filter(ImageFilter.MaxFilter(3))
    res = im.filter(ImageFilter.GaussianBlur(0.6)).convert("RGBA")   # the gif's checkered dots
    res.putalpha(alpha)
    return res


if __name__ == "__main__":
    gif = Image.open(os.path.join(HERE, "bonk_choy_original.gif"))
    cuts = []
    for i in range(FRAMES):
        gif.seek(i * LOOP // FRAMES)
        cuts.append(cut(gif.convert("RGB")))
    boxes = [c.getbbox() for c in cuts]
    box = (min(b[0] for b in boxes), min(b[1] for b in boxes), max(b[2] for b in boxes), max(b[3] for b in boxes))
    scale = TALL / (box[3] - box[1])
    print(box, scale)

    def save(im, name, crop):
        pic = im.crop(crop).convert("RGBa")
        pic = pic.resize((round(pic.width * scale), round(pic.height * scale)), Image.LANCZOS).convert("RGBA")
        pic.save(os.path.join(OUT, name + ".png"))

    for i, c in enumerate(cuts):
        save(c, f"bonk_choy_{i}", box)

    # For the punches: him without one of his fists, and the fist by itself (gif pixels of the first frame)
    first = cuts[0]
    right_arm = [(119, 62), (150, 62), (150, 112), (122, 112), (118, 104), (122, 98), (123, 90), (122, 78)]
    left_arm = [(40, 56), (74, 60), (80, 66), (85, 70), (88, 76), (87, 84), (79, 88), (73, 90), (74, 96), (78, 101), (84, 106), (84, 114), (40, 114)]
    left_fist = [(40, 56), (70, 61), (77, 68), (84, 71), (88, 76), (87, 84), (79, 88), (74, 91), (60, 91), (50, 84)]
    bite = [(80, 66), (90, 66), (90, 88), (77, 90), (74, 82), (76, 72)]   # his side, behind the left fist

    def region(im, poly, keep):
        mask = Image.new("L", im.size, 0 if keep else 255)
        ImageDraw.Draw(mask).polygon(poly, fill=255 if keep else 0)
        res = Image.new("RGBA", im.size, (0, 0, 0, 0))
        res.paste(im, (0, 0), mask)
        return res

    side = Image.new("RGBA", first.size, (0, 0, 0, 0))
    ImageDraw.Draw(side).polygon(bite, fill=(150, 206, 52, 255))
    ImageDraw.Draw(side).line([bite[0], bite[5], bite[4], bite[3]], fill=(16, 34, 6, 255), width=2)
    side.alpha_composite(region(first, left_arm, False))
    fist = region(first, left_fist, True)   # his back one, it's all there; mirrored for the punches to the left
    fist = fist.crop(fist.getbbox())

    pad = 56   # room on both sides, so his middle stays the picture's middle
    for name, body, shoulder, way in (("right", region(first, right_arm, False), (120, 84), 1), ("left", side, (76, 80), -1)):
        for step, reach in enumerate((20, 36, 50)):
            pic = Image.new("RGBA", (first.width + pad * 2, first.height), (0, 0, 0, 0))
            hand = (shoulder[0] + pad + way * reach, shoulder[1] - 2)
            start = (shoulder[0] + pad - way * 6, shoulder[1])
            draw = ImageDraw.Draw(pic)
            draw.line([start, (hand[0] - way * 8, hand[1])], fill=(10, 34, 8, 255), width=13)
            draw.line([start, (hand[0] - way * 8, hand[1])], fill=(40, 122, 34, 255), width=9)
            draw.line([(start[0], start[1] - 2), (hand[0] - way * 8, hand[1] - 2)], fill=(74, 164, 52, 255), width=3)
            pic.alpha_composite(body, (pad, 0))
            glove = fist if way > 0 else fist.transpose(Image.FLIP_LEFT_RIGHT)
            pic.alpha_composite(glove, (hand[0] - glove.width // 2, hand[1] - glove.height + 9))
            save(pic, f"bonk_choy_{name}_{step}", (box[0], box[1], box[2] + pad * 2, box[3]))
