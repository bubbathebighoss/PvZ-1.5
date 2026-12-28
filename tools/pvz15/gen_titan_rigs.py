"""v5.41: the moving titans from Bubba's own sprite sheets (tools/pvz15/*_sprites.webp; v5.58: and the Armor Pumpkin). Every piece is put where it is in
Bubba's finished drawing (*_original.webp), so standing still they look like the drawings. Writes one picture with all the
pieces for each (mod-art/rig_*.png) and src/Lawn/TitanRigData.h, the list of pieces that TitanRig.h moves.
Pieces are numbered in reading order as scipy finds them; NUMBERS=<folder> saves the sheets with the numbers on them.
Run: python tools/pvz15/gen_titan_rigs.py, then gen_modart.py (needs numpy, scipy and opencv-python)"""
import os
import cv2
import numpy as np
from PIL import Image, ImageDraw
from scipy import ndimage

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, "..", "..")


def barrel(x, y):   # by the middle of its mouth
    return x - 55, y


# (piece, x, y in the drawing's pixels, {options}): back to front.
# options: rot (degrees), size, bone, tag (what TitanRig.h does with it), sway = (pivot x, pivot y, degrees, phase)
PEA = dict(size=.8, bone="HEAD", tag="PEA")
L1, L2, L3 = (330, 215, 2.6, 0.0), (330, 330, 2.6, 0.9), (360, 400, 2.4, 1.8)
B1, B2 = (400, 800, 1.6, 0.4), (470, 850, 1.6, 2.2)
TURRET = [
    (30, 243, 800, dict(sway=B1)), (4, 102.5, 750, dict(sway=B1)),
    (5, 527, 812, dict(sway=B2)), (36, 615, 740, dict(sway=B2)),
    (47, 328, 659, dict(bone="STEM")),
    (35, 515, 255, dict(bone="HEAD", sway=(470, 280, 3.0, 3.0))), (31, 491, 182.5, dict(bone="HEAD", sway=(470, 280, 3.0, 3.0))),
    (27, 294, 303, dict(bone="HEAD", sway=L2)), (34, 197.5, 265, dict(bone="HEAD", sway=L2)),
    (45, 404, 248, dict(bone="HEAD", sway=L1)), (0, 291, 178.75, dict(bone="HEAD", sway=L1)),
    (52, 262, 391, dict(bone="HEAD", sway=L3)), (25, 130, 363.75, dict(bone="HEAD", sway=L3)),
    (33, 345, 424, dict(bone="HEAD", sway=(400, 420, 2.0, 2.6))), (42, 228.75, 403.75, dict(bone="HEAD", sway=(400, 420, 2.0, 2.6))),
    (51, 717, 591, dict(bone="HEAD")), (37, 794, 448, dict(bone="HEAD")), (53, 530, 435, dict(bone="HEAD")),
    (6, 571, 446, dict(bone="HEAD", tag="EYE_MAD")), (8, 571, 446, dict(bone="HEAD", tag="EYE_SHUT")),
    *[(1, *barrel(922, 450), dict(bone="HEAD", tag="BARREL")) for _ in range(7)],   # TitanRig.h puts them in a ring
    (21, 778, 439, dict(bone="HEAD")), (54, 526.25, 341.25, dict(bone="HEAD")), (2, 420, 494, dict(bone="HEAD")),
    *[(3, x, y, PEA) for x, y in ((372, 575), (437, 575), (502, 575), (567, 575), (632, 575), (697, 576), (749, 577))],
    (49, 624, 621, dict(bone="HEAD")), (13, 346, 520.5, dict(bone="HEAD")),
    (55, 280, 852, dict(sway=(420, 930, 1.2, 1.5))), (40, 102.5, 894, dict(sway=(420, 930, 1.2, 1.5))),
    (38, 655, 856, dict(sway=(560, 930, 1.2, 0.2))), (19, 772, 854, dict(sway=(560, 930, 1.2, 0.2))),
    (16, 415, 867.5, dict()), (18, 319, 880, dict()),
]
VINE = (300, 480, 2.0, 0.0)
MAW = [
    (25, 240, 252, dict(size=1.1, sway=(300, 330, 3.0, 0.5))), (28, 190, 378, dict(sway=VINE)), (2, 165, 255, dict(sway=(300, 330, 3.0, 0.5))),
    (4, 265, 160, dict(sway=(300, 330, 3.0, 0.5))), (31, 695, 500, dict(size=.8, sway=(600, 640, 3.0, 1.0))),
    (23, 364, 446, dict()), (5, 308, 486, dict(sway=VINE)),
    (21, 455, 195, dict(sway=(440, 260, 4.0, 0.3))), (18, 400, 172, dict(sway=(400, 280, 4.0, 1.4))), (1, 358, 212, dict(sway=(400, 280, 4.0, 2.3))),
    (0, 278, 238, dict(sway=(370, 300, 3.5, 3.0))), (6, 290, 322, dict(sway=(400, 330, 3.5, 4.0))), (27, 312, 352, dict(sway=(410, 340, 3.5, 5.0))),
    (14, 130, 440, dict(sway=(230, 590, 2.5, 0.7))), (37, 205, 565, dict(sway=(380, 650, 2.0, 1.9))),
    (10, 285, 545, dict(size=.9, sway=(300, 690, 2.5, 3.2))), (26, 228, 618, dict(sway=(360, 670, 1.8, 4.1))),
    (30, 575, 425, dict()), (32, 590, 425, dict(rot=-12, bone="TONGUE")), (40, 436, 414, dict(bone="JAW")), (39, 560, 400, dict(bone="JAW")),
    (19, 410, 345, dict()), (29, 750, 502, dict(bone="LIP")), (41, 680, 562, dict(bone="LIP")),
    (36, 672, 345, dict(bone="JAW")), (7, 757, 275, dict(bone="JAW")), (3, 813, 247, dict(bone="JAW")),
    (17, 443, 156, dict(bone="JAW", sway=(460, 175, 3.0, 0.0))), (11, 523, 105, dict(bone="JAW", sway=(535, 150, 3.0, 0.8))),
    (8, 604, 84, dict(bone="JAW", sway=(608, 150, 3.0, 1.6))), (9, 684, 105, dict(bone="JAW", sway=(680, 155, 3.0, 2.4))),
    (35, 611, 266, dict(bone="JAW")),
    (33, 533, 446, dict(bone="LIP")), (38, 840, 482, dict(bone="LIP")), (34, 610, 552, dict(bone="LIP")), (12, 387, 411, dict()),
    (20, 387, 594, dict(sway=(480, 680, 1.8, 5.2))),
]
BROOD = [
    (25, 297.75, 157.5, dict(bone="CAP")),
    (14, 435, 215, dict(tag="SMALL", sway=(420, 260, 3.0, 0.0))), (4, 480, 300, dict(tag="SMALL", sway=(440, 330, 3.0, 1.0))),
    (15, 452, 322, dict(tag="SMALL", sway=(430, 350, 3.0, 2.0))),
    (1, 212, 297, dict()), (27, 215, 366, dict()),
    (28, 333, 246.75, dict(bone="FACE")), (16, 343, 204, dict(bone="FACE", tag="EYE_SHUT")),
    (18, 338, 344, dict()), (2, 238, 362, dict()), (11, 440, 300, dict()),
    (9, 295.5, 187.5, dict(bone="FACE", tag="BROW")), (10, 382.5, 171, dict(bone="FACE", tag="BROW")),
    (5, 209.25, 339, dict(tag="SMALL", sway=(240, 370, 2.5, 3.0))),
    (0, 151.5, 326.25, dict(tag="MOUTH", sway=(200, 350, 3.0, 4.0))), (23, 177, 252, dict(tag="MOUTH", sway=(220, 290, 3.0, 5.0))),
    (21, 459.75, 282.75, dict(tag="MOUTH", sway=(430, 300, 3.0, 0.6))),
    (26, 369, 271.5, dict(bone="FACE")),
    (3, 308, 383, dict()), (7, 307.5, 362.25, dict(tag="SMALL", sway=(308, 400, 4.0, 1.6))),
    (24, 404, 374, dict()), (8, 408.75, 349.5, dict(tag="SMALL", sway=(405, 390, 4.0, 2.6))),
    (22, 270, 303.75, dict(tag="MOUTH", sway=(300, 330, 2.5, 3.6))),
]
JICAMA = [
    (16, 53.75, 161.25, dict(sway=(95, 175, 14.0, 0.0))), (11, 48.75, 278.75, dict(sway=(90, 247, 14.0, 1.3))),
    (24, 92.5, 352.5, dict(sway=(140, 320, 12.0, 2.6))), (17, 356.25, 207.5, dict(sway=(325, 220, 14.0, 3.9))),
    (26, 327.5, 308.75, dict(sway=(300, 295, 14.0, 5.2))), (23, 228.75, 340, dict(sway=(260, 325, 10.0, 0.7))),
    (10, 150, 78.75, dict(bone="HAT")),
    (22, 205, 223.75, dict()), (33, 160, 222, dict(tag="EYE_SHUT")), (30, 256, 185, dict(tag="EYE_SHUT")),
    (4, 161.25, 173.75, dict(tag="BROW")), (32, 228.75, 153.75, dict(tag="BROW")),
    (29, 140, 67.5, dict(bone="HAT")),
]
# v5.58: the Armor Pumpkin, in two halves of a magnet that move apart and together. Pieces from 100 on are made in armor_extras()
LEAF = (850, 470, 4.0, 0.0)
FEATHER = (150, 490, 3.0, 1.0)
ARMOR_BACK = [
    (69, 290, 504, dict(bone="LEFT")), (70, 730, 499, dict(bone="RIGHT")), (72, 100, 445, dict(bone="LEFT", sway=FEATHER)),
    (52, 887, 434, dict(bone="RIGHT", sway=LEAF)), (10, 944, 412, dict(bone="RIGHT", sway=(890, 440, 6.0, 0.6))),
    (79, 839, 417, dict(bone="RIGHT", sway=(840, 460, 3.0, 1.7))), (53, 915, 503, dict(bone="RIGHT", sway=(900, 440, 5.0, 2.6))),
    *[(n, 505, 375, dict(tag="SPARK")) for n in (18, 7, 22, 19)],
    *[(n, 505, 420, dict(tag="SPARK")) for n in (28, 12, 29, 8)],
]
ARMOR_FRONT = [
    (100, 290, 504, dict(bone="LEFT")), (101, 730, 499, dict(bone="RIGHT")),   # the shell behind the holes in the plates
    (39, 370, 553, dict(bone="LEFT")), (71, 683, 553, dict(bone="RIGHT")),
    (76, 227.5, 561.5, dict(bone="LEFT", tag="WHOLE")), (74, 227.5, 561.5, dict(bone="LEFT", tag="CRACKED")), (78, 227.5, 561.5, dict(bone="LEFT", tag="BROKEN")),
    (75, 809.5, 557.5, dict(bone="RIGHT", tag="WHOLE")), (77, 809.5, 557.5, dict(bone="RIGHT", tag="CRACKED")), (73, 809.5, 557.5, dict(bone="RIGHT", tag="BROKEN")),
    *[(n, 520, y, dict(tag="SPARK")) for y, row in ((466, (18, 7, 22, 11)), (512, (12, 28, 24, 19)), (558, (46, 40, 20, 9)), (606, (25, 58, 41, 50)), (654, (13, 60, 32, 68))) for n in row],
]
# name, sheet, drawing's piece size against the sheet's, the pictures' size in the drawing's pixels against the sheet's,
# where the drawing's pixel (0, 0) is on the lawn and how big its pixels are there (the same spots as the old still pictures)
ARMOR_ZOOM = 176 / 992
ARMOR_X, ARMOR_Y = -8 - 8 * ARMOR_ZOOM, 84 - 708 * ARMOR_ZOOM
RIGS = [
    ("TURRET", "gatling_turret", TURRET, 1.24, .36, 10 - 16 * 140 / 968, -38 - 119 * 140 / 968, 140 / 968),
    ("MAW", "titan_chomper", MAW, 4.1, 1.0, -5, -48, 170 / 897),
    ("BROOD", "brood_shroom", BROOD, .905, .48, 1, -24, 158 / 600),
    ("JICAMA", "jicamagicker", JICAMA, 1.02, .42, 1, 8, 82 / 402),
    ("ARMOR_BACK", "armor_pumpkin", ARMOR_BACK, 2.26, 1.0, ARMOR_X, ARMOR_Y, ARMOR_ZOOM),
    ("ARMOR_FRONT", "armor_pumpkin", ARMOR_FRONT, 2.26, 1.0, ARMOR_X, ARMOR_Y, ARMOR_ZOOM),
]


def pieces(sheet):
    a = np.array(sheet)
    lab, _ = ndimage.label(a[..., 3] > 40, np.ones((3, 3)))
    out = []
    for i, (y, x) in enumerate(ndimage.find_objects(lab), 1):
        m = lab[y, x] == i
        if m.sum() < 60:
            continue
        p = a[y, x].copy()
        p[~ndimage.binary_dilation(m, iterations=1)] = 0
        out.append((p, x.start, y.start))
    return out


def shrink(p, k):
    im = Image.fromarray(p, "RGBA")
    if k == 1:
        return im
    return im.convert("RGBa").resize((max(1, round(im.width * k)), max(1, round(im.height * k))), Image.LANCZOS).convert("RGBA")


def feather(p):   # the eye pieces are square cuts out of the face: fade their edges into it
    h, w = p.shape[:2]
    y, x = np.mgrid[0:h, 0:w]
    edge = np.minimum(np.minimum(x, w - 1 - x), np.minimum(y, h - 1 - y)) / 14.0
    p = p.copy()
    p[..., 3] = (p[..., 3] * np.clip(edge, 0, 1)).astype(np.uint8)
    return p


def armor_extras(all_pieces):   # 100 and 101: the shell where a front plate goes, so the holes in it don't show what's inside him
    out = {}
    for new, body, bx, by, plates in ((100, 69, 290, 504, ((74, 227.5, 561.5), (76, 227.5, 561.5), (78, 227.5, 561.5))),
                                      (101, 70, 730, 499, ((73, 809.5, 557.5), (75, 809.5, 557.5), (77, 809.5, 557.5)))):
        p = all_pieces[body][0].copy()
        h, w = p.shape[:2]
        keep = np.zeros((h, w), bool)
        for n, px, py in plates:
            m = all_pieces[n][0][..., 3] > 128
            at = np.zeros((h * 3, w * 3), bool)
            y0, x0 = round(h * 1.5 + (py - by) / 2.26 - m.shape[0] / 2), round(w * 1.5 + (px - bx) / 2.26 - m.shape[1] / 2)
            at[y0:y0 + m.shape[0], x0:x0 + m.shape[1]] = m
            at = ndimage.binary_fill_holes(ndimage.binary_closing(at, iterations=6))
            keep |= ndimage.binary_erosion(at, iterations=2)[h:2 * h, w:2 * w]
        p[~keep] = 0
        out[new] = p
    return out


def magnet(p, half, soft, brown=False):
    """v5.58: a titan in an Armor Pumpkin: blue left of `half`, red right of it (pixels), greys and yellows as they were (brown=True: his too)"""
    h, w = p.shape[:2]
    hsv = cv2.cvtColor(p[..., :3], cv2.COLOR_RGB2HSV).astype(np.float32)
    hue, sat = hsv[..., 0] * 2, hsv[..., 1] / 255
    much = np.clip((sat - .18) / .15, 0, 1) * np.clip((hue - (18 if brown else 58)) / 14, 0, 1) * np.clip((345 - hue) / 10, 0, 1)
    side = np.clip((np.arange(w)[None, :] - half) / soft + .5, 0, 1)
    out = np.zeros((h, w, 3), np.float32)
    for to, share, dark in ((192, 1 - side, 1.12), (356, side, .95)):
        c = hsv.copy()
        c[..., 0], c[..., 1] = to / 2, np.clip(hsv[..., 1] * 1.05, 0, 255)
        c[..., 2] = np.clip(hsv[..., 2] * dark, 0, 255)
        out += cv2.cvtColor(c.astype(np.uint8), cv2.COLOR_HSV2RGB) * share[..., None]
    q = p.copy()
    q[..., :3] = (out * much[..., None] + p[..., :3] * (1 - much[..., None])).astype(np.uint8)
    return q


MAGNET_RIGS = ("TURRET", "MAW", "BROOD")   # the same pieces in the same places on a second picture, rig_*_magnet.png

lines = ["// PvZ 1.5 (v5.41): where every piece of the moving titans is. Made by tools/pvz15/gen_titan_rigs.py, don't edit it by hand",
         "#pragma once", '#include "TitanRig.h"', "", "namespace TitanRig", "{"]
for name, base, parts, fit, res, ox, oy, zoom in RIGS:
    armor = name.startswith("ARMOR")
    sheet = Image.open(os.path.join(HERE, base + ("_sprites_original.webp" if armor else "_sprites.webp"))).convert("RGBA")
    all_pieces = pieces(sheet)
    file = f"rig_{name.lower()}" if armor else f"rig_{base}"
    if os.environ.get("NUMBERS"):
        d = ImageDraw.Draw(sheet)
        for i, (p, x, y) in enumerate(all_pieces):
            d.text((x, y), str(i), fill=(255, 0, 0, 255))
        sheet.save(os.path.join(os.environ["NUMBERS"], base + ".png"))
    # every piece used once, in rows on one picture
    small, colored = {}, {}
    extras = armor_extras(all_pieces) if armor else {}
    for n, px, _, o in parts:
        p = extras[n] if n in extras else all_pieces[n][0]
        if name == "TURRET" and n == 13:   # the plate without its two holes: Bubba's drawing has none
            hole = np.zeros(p.shape[:2], np.uint8)
            hole[36:98, 14:60] = 255
            hole = cv2.dilate(((hole > 0) & (p[..., :3].max(-1) < 150)).astype(np.uint8) * 255, np.ones((7, 7)))
            p = p.copy()
            p[..., :3] = cv2.inpaint(p[..., :3].copy(), hole, 5, cv2.INPAINT_TELEA)
        if (name, n) in (("TURRET", 6), ("TURRET", 8), ("BROOD", 16)):
            p = feather(p)
        if name in MAGNET_RIGS and n not in small:
            size = fit * zoom * o.get("size", 1)
            colored[n] = shrink(p if o.get("tag") == "PEA" else magnet(p, p.shape[1] / 2 + (80 - ox - px * zoom) / size, 7 / size), res)
        small.setdefault(n, shrink(p, res))
    at, x, y, row, WIDE = {}, 2, 2, 0, 512
    for n, im in sorted(small.items(), key=lambda s: -s[1].height):
        if x + im.width + 2 > WIDE:
            x, y, row = 2, y + row + 3, 0
        at[n] = (x, y)
        x += im.width + 3
        row = max(row, im.height)
    for ims, end in ((small, ""), (colored, "_magnet")):
        if not ims:
            continue
        atlas = Image.new("RGBA", (WIDE, y + row + 2), (0, 0, 0, 0))
        for n, im in ims.items():
            atlas.paste(im, at[n])
        atlas.save(os.path.join(ROOT, "mod-art", f"{file}{end}.png"))

    lines += [f'const char* const {name}_PICTURE = "{file}";', f"constexpr Part {name}[] = {{"]
    for n, px, py, o in parts:
        im = small[n]
        sway = o.get("sway")
        s = (ox + sway[0] * zoom, oy + sway[1] * zoom, sway[2], sway[3]) if sway else (0, 0, 0, 0)
        lines.append(f"    {{ {at[n][0]}, {at[n][1]}, {im.width}, {im.height}, {ox + px * zoom:.2f}f, {oy + py * zoom:.2f}f, {fit * zoom / res * o.get('size', 1):.4f}f, {o.get('rot', 0):.1f}f, "
                     f"BONE_{o.get('bone', 'ROOT')}, TAG_{o.get('tag', 'NONE')}, {s[0]:.1f}f, {s[1]:.1f}f, {s[2]:.1f}f, {s[3]:.1f}f }},")
    lines += ["};"]
    print(name, atlas.size)
lines += ["}"]
with open(os.path.join(ROOT, "src", "Lawn", "TitanRigData.h"), "w", newline="\n") as f:
    f.write("\n".join(lines) + "\n")

# v5.58: the still pictures of the titans in an Armor Pumpkin: the Jugger-nut's and the Melon Cannon's, and one of each for
# his seed packet, sitting as high in the shell as ArmorPumpkin_Lift has him
ART = os.path.join(ROOT, "mod-art")


def still(name):
    im = np.array(Image.open(os.path.join(ART, name + ".png")).convert("RGBA"))
    return Image.fromarray(magnet(im, im.shape[1] / 2, 7, name.startswith("jugger")), "RGBA")


for name in ("jugger_nut_1", "jugger_nut_2", "jugger_nut_3", "melon_cannon_body", "melon_cannon_gun"):
    still(name).save(os.path.join(ART, name + "_magnet.png"))
back = Image.open(os.path.join(ART, "armor_pumpkin_back.png")).convert("RGBA")
front = Image.open(os.path.join(ART, "armor_pumpkin_front_1.png")).convert("RGBA")
for name, inside, lift, bottom in (("gatling_pumpkin", "gatling_turret", 10, 84), ("chomp_o_lantern", "titan_chomper", 14, 88),
                                   ("jugger_pumpkin", "jugger_nut_1", 10, 86), ("broodkin", "brood_shroom", 20, 86), ("pumpkin_cannon", "melon_cannon", 12, 86)):
    pic = Image.new("RGBA", (180, 200), (0, 0, 0, 0))
    for im, b in ((back, 84), (still(inside), bottom - lift), (front, 84)):   # 84: the shell's bottom, below the top of the tile
        pic.alpha_composite(im, (90 - im.width // 2, 190 - 84 + b - im.height))
    pic.crop(pic.getbbox()).save(os.path.join(ART, name + ".png"))
