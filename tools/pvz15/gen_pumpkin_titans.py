"""PvZ 1.5 (v5.67): the looks of the Armor Pumpkin's five fusions, all put together from Bubba's own drawings: the Armor
Pumpkin's shell in the other titan's colors (the same pieces in the same places as rig_armor_back / rig_armor_front, see
gen_titan_rigs.py, so run that one first), and pieces of the titan built into it. `a` goes behind the plants in him, `b` and `c`
in front. Run: python3 tools/pvz15/gen_pumpkin_titans.py, then gen_modart.py. ArmorTitans.cpp (DrawHalf) has the same spots as PARTS."""
import os
import cv2
import numpy as np
from PIL import Image, ImageDraw, ImageEnhance

ART = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "mod-art")


def art(name):
    return Image.open(os.path.join(ART, name + ".png")).convert("RGBA")


# hue (degrees), saturation x, brightness x for the blue half and the red half
COLORS = {
    "gatling": ((92, .95, .95), (100, .22, .85)),
    "chomp":   ((285, .95, .82), (110, .8, .72)),
    "jugger":  ((40, .95, .80), (28, .85, .72)),
    "brood":   ((292, .80, .62), (62, .42, 1.25)),
    "cannon":  ((95, 1.0, .72), (352, .92, 1.05)),
    "cabbage": ((82, .80, 1.12), (108, .85, .68)),   # v5.83
    "butter":  ((50, .62, 1.30), (38, .88, 1.08)),   # v5.84
    "crown":   ((47, 1.05, 1.15), (36, .95, 1.35)),   # v5.96: the Crown Pumpkin, all gold (ArmorPumpkin.cpp draws his crown)
}


def recolor(im, name):
    p = np.array(im)
    hsv = cv2.cvtColor(p[..., :3], cv2.COLOR_RGB2HSV).astype(np.float32)
    hue = hsv[..., 0] * 2
    out = hsv.copy()
    for is_half, (to, sat, val) in zip(((hue > 160) & (hue < 230), (hue > 335) | (hue < 20)), COLORS[name]):
        half = is_half & (hsv[..., 1] > 25)
        out[..., 0][half] = to / 2
        out[..., 1][half] = np.clip(hsv[..., 1][half] * sat, 0, 255)
        out[..., 2][half] = np.clip(hsv[..., 2][half] * val, 0, 255)
    p[..., :3] = cv2.cvtColor(out.astype(np.uint8), cv2.COLOR_HSV2RGB)
    return Image.fromarray(p, "RGBA")


def part(name, box=None, size=1.0, turn=0.0, squash=1.0):
    im = art(name)
    im = im.crop(box or im.getbbox())
    im = im.crop(im.getbbox())
    im = im.resize((round(im.width * size), round(im.height * size * squash)), Image.LANCZOS)
    return im.rotate(turn, Image.BICUBIC, expand=True) if turn else im


def nut_bowl(stage, res=4):   # the Jugger-nut with his top off, as wide as the shell; cut at a bigger size, so the edge is smooth
    im = art(f"jugger_nut_{stage}")
    im = im.crop(im.getbbox()).resize((172 * res, 108 * res), Image.LANCZOS)
    p = np.array(im)
    x = np.arange(172 * res) / res
    rim = 45 + 5 * np.abs(((x / 14.0) % 2) - 1) - 7 * ((x - 86) / 86.0) ** 2   # a broken edge, higher at the sides
    y = np.arange(108 * res)[:, None] / res
    p[(y >= rim) & (y < rim + 1.6) & (p[..., 3] > 100)] = (25, 18, 8, 255)   # a dark outline along it
    p[y[:, 0][:, None] < rim[None, :]] = 0
    im = Image.fromarray(p, "RGBA").resize((172, 108), Image.LANCZOS)
    return im.crop(im.getbbox())


def build(size, pieces, res=3):
    """pieces cut from the moving titans' sheets, put together: (sheet, box, size, x, y, turn, mirror), x and y are the middle"""
    out = Image.new("RGBA", (size[0] * res, size[1] * res), (0, 0, 0, 0))
    for sheet, box, big, x, y, turn, mirror in pieces:
        im = art(sheet).crop(box)
        im = im.resize((round(im.width * big * res), round(im.height * big * res)), Image.LANCZOS)
        if mirror:
            im = im.transpose(Image.FLIP_LEFT_RIGHT)
        im = im.rotate(turn, Image.BICUBIC, expand=True)
        out.alpha_composite(im, (round(x * res - im.width / 2), round(y * res - im.height / 2)))
    return out.resize(size, Image.LANCZOS)


T = "rig_gatling_turret"
BARREL = (251, 283, 300, 309)


def gun():
    return build((104, 60), [(T, (112, 2, 185, 94), .56, 58, 28, 0, False)] +
                 [(T, BARREL, .56, 74 + dx, 28 + dy, 0, False) for dx, dy in ((0, -14), (-6, -6), (4, -5), (-6, 5), (4, 6), (0, 15))] +
                 [(T, (2, 233, 158, 280), .56, 48, 44, 3, False)])


def helmet():
    return build((60, 40), [(T, (2, 107, 120, 173), .46, 30, 20, 4, False)])


def plume():
    return build((64, 60), [(T, (423, 2, 486, 69), .5, 20, 34, 35, False), (T, (334, 2, 420, 77), .5, 40, 36, 50, False), (T, (262, 107, 370, 168), .42, 28, 18, 20, True)])


# v5.76 (Bubba: "just like add their heads or their shooters on the front and change their color"): the Maw's head in two
# pictures of the same size, so the jaw can turn; the hinge is at 66.7, 70.5 in titan_chomper_jaw
MAW_BOX, MAW_SIZE = (57, 0, 170, 136), .68


def maw(*layers):
    out = Image.new("RGBA", (170, 136), (0, 0, 0, 0))
    for im in layers:
        out.alpha_composite(im)
    out = out.crop(MAW_BOX)
    return out.resize((round(out.width * MAW_SIZE), round(out.height * MAW_SIZE)), Image.LANCZOS)


def mouth():   # the inside of his mouth with the lower lip, without the leaves and stems under it
    body = np.array(art("titan_chomper_body"))
    inside = np.zeros((136 * 4, 170 * 4), np.uint8)
    cv2.fillPoly(inside, [np.array([(60, 52), (93, 51), (133, 63), (154, 66), (170, 74), (170, 102), (152, 125), (124, 133), (84, 119), (63, 90)]) * 4], 255)
    body[..., 3] = np.minimum(body[..., 3], cv2.resize(inside, (170, 136), interpolation=cv2.INTER_AREA))
    return maw(Image.fromarray(body, "RGBA"), art("titan_chomper_lip"))


def lettuce():   # v5.83: the Cabbage Cannon without his cart, his leaves cut off in the shade of the shell
    im = art("cabbage_cannon_top")
    left, top, right, bottom = im.getbbox()
    im = im.crop((left, top, right, bottom - 9))   # not the plank he sits on
    shade = np.array(im).astype(np.float32)
    shade[-26:, :, :3] *= np.linspace(1, .22, 26)[:, None, None]
    im = Image.fromarray(shade.astype(np.uint8), "RGBA")
    return im.resize((round(im.width * .64), round(im.height * .64)), Image.LANCZOS)


def cob():   # v5.84: the Pyro Cannon without his cart and his flames, in a Cob Cannon's green and yellow, with Bubba's butter on top
    def shape(points):
        m = np.zeros((89 * 4, 158 * 4), np.uint8)
        cv2.fillPoly(m, [(np.array(points) * 4).astype(np.int32)], 255)
        return cv2.resize(m, (158, 89), interpolation=cv2.INTER_AREA)
    p = np.array(art("pyro_cannon"))
    husk = shape([(36, 49), (31, 42), (30, 31), (32, 20), (40, 12), (52, 7), (70, 5), (100, 10), (122, 11), (126, 10), (123, 2), (132, 3), (134, 9), (139, 7), (143, 14), (144, 21), (149, 32), (149, 42), (143, 49)])
    corn = shape([(110, 34), (117, 27), (130, 18), (142, 22), (149, 32), (149, 42), (143, 49), (129, 48)]) > 127
    p[..., 3] = np.minimum(p[..., 3], husk)
    hsv = cv2.cvtColor(p[..., :3], cv2.COLOR_RGB2HSV).astype(np.float32)
    hue = np.where(hsv[..., 0] > 90, hsv[..., 0] - 180, hsv[..., 0]) * 2
    green = ~corn & (hsv[..., 1] > 60)
    hsv[..., 0][green] = (np.clip(104 - hue, 66, 116) / 2)[green]   # the glowing cracks turn into lighter veins
    hsv[..., 1][green] *= .82
    hsv[..., 2][green] *= .86
    p[..., :3] = cv2.cvtColor(np.clip(hsv, 0, 255).astype(np.uint8), cv2.COLOR_HSV2RGB)
    shade = p.astype(np.float32)
    shade[37:49, :, :3] *= np.linspace(1, .45, 12)[:, None, None]
    out = Image.new("RGBA", (158, 104), (0, 0, 0, 0))
    out.alpha_composite(Image.fromarray(shade.astype(np.uint8), "RGBA"), (0, 15))
    butter = part("butter", None, .42)
    out.alpha_composite(butter, (64, 0))
    out = out.crop(out.getbbox())
    return out.resize((round(out.width * .66), round(out.height * .66)), Image.LANCZOS)


def crown(res=8):   # v5.96: three points with a jewel in each, drawn
    w, h = 44, 32
    im = Image.new("RGBA", (w * res, h * res), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    s = lambda pts: [(x * res, y * res) for x, y in pts]
    shape = [(5, 28), (2, 9), (13, 17), (22, 4), (31, 17), (42, 9), (39, 28)]
    d.line(s(shape + shape[:2]), fill=(60, 32, 4, 255), width=4 * res, joint="curve")
    d.polygon(s(shape), fill=(255, 205, 45, 255))
    d.polygon(s([(5, 28), (2, 9), (13, 17), (22, 4), (22, 28)]), fill=(255, 226, 100, 255))
    d.polygon(s([(4.2, 23), (39.8, 23), (39, 28), (5, 28)]), fill=(222, 150, 20, 255))
    dot = lambda x, y, r, c: (d.ellipse(s([(x - r - 1, y - r - 1), (x + r + 1, y + r + 1)]), fill=(60, 32, 4, 255)), d.ellipse(s([(x - r, y - r), (x + r, y + r)]), fill=c),
                              d.ellipse(s([(x - r * .5, y - r * .6), (x + r * .1, y)]), fill=(255, 255, 255, 220)))
    for x, y, r, c in ((3, 8, 2, (90, 215, 240, 255)), (22, 4, 2.4, (230, 40, 50, 255)), (41, 8, 2, (90, 215, 240, 255)), (22, 20, 3.2, (230, 40, 50, 255))):
        dot(x, y, r, c)
    return im.resize((w, h), Image.LANCZOS)


PIECES = {
    "crown_b": crown,
    "gatling_a": plume, "gatling_b": gun, "gatling_c": helmet,
    "chomp_b": mouth, "chomp_c": lambda: maw(art("titan_chomper_jaw")),
    "jugger_b": lambda: nut_bowl(1), "jugger_b2": lambda: nut_bowl(2), "jugger_b3": lambda: nut_bowl(3),
    "brood_b": lambda: part("brood_shroom", None, .58),
    "cannon_b": lambda: part("melon_cannon_gun"),
    "cabbage_b": lettuce,
    "butter_b": cob,
    "butter_dark": lambda: ImageEnhance.Brightness(PIECES["butter_b"]()).enhance(.62),
    "cannon_dark": lambda: ImageEnhance.Brightness(PIECES["cannon_b"]()).enhance(.62),
}
# the middle of each piece on the lawn, from the plant's corner
PARTS = {
    "crown_b": (80, 16),
    "gatling_a": (14, 2), "gatling_b": (126, 38), "gatling_c": (36, 14),
    "chomp_b": (148, 40), "chomp_c": (148, 40),
    "jugger_b": (80, 54), "jugger_b2": (80, 54), "jugger_b3": (80, 54),
    "brood_b": (146, 43), "cannon_b": (158, 44), "cabbage_b": (134, 39), "butter_b": (132, 36),
}
NEW = ("chomp", "brood", "cannon")   # drawn again in v5.76, so under new names (an old copy on the player's computer would win)

if __name__ == "__main__":
    sheet = Image.new("RGBA", (len(COLORS) * 220, 440), (90, 150, 70, 255))
    for i, name in enumerate(COLORS):
        for side in ("back", "front"):
            recolor(art(f"rig_armor_{side}"), name).save(os.path.join(ART, f"pt_{name}_{side}.png"))
        made = {}
        for key, make in PIECES.items():
            if key.startswith(name):
                made[key] = make()
                made[key].save(os.path.join(ART, f"{'pt2' if name in NEW else 'pt'}_{key}.png"))
        pic = Image.new("RGBA", (220, 220), (0, 0, 0, 0))   # the plant's corner is at 30, 100
        shell = {s: recolor(art("armor_pumpkin_" + s), name) for s in ("back", "front_1")}
        inside = Image.new("RGBA", (220, 220), (0, 0, 0, 0))

        def put(to, im, at):
            to.alpha_composite(im, (round(30 + at[0] - im.width / 2), round(100 + at[1] - im.height / 2)))
        for step, to in (("a", pic), ("back", pic), ("in", inside), ("front_1", pic), ("b", pic), ("c", pic)):
            if step in shell:
                put(to, shell[step], (80, 84 - shell[step].height / 2))
            elif name + "_" + step in made:
                put(to, made[name + "_" + step], PARTS[name + "_" + step])
        sheet.alpha_composite(pic, (i * 220, 0))
        # the same with two plants in him, to look at
        two = Image.new("RGBA", (220, 220), (0, 0, 0, 0))
        if name + "_a" in made:
            put(two, made[name + "_a"], PARTS[name + "_a"])
        put(two, shell["back"], (80, 84 - 36))
        for x, who in ((40, "bonk_choy_0"), (120, "bloom_o_rang")):
            w = art(who)
            w = w.crop(w.getbbox())
            put(two, w, (x, 74 - w.height / 2))
        put(two, shell["front_1"], (80, 84 - 36))
        if name + "_b" in made:
            put(two, made[name + "_b"], PARTS[name + "_b"])
        if name + "_c" in made:
            put(two, made[name + "_c"], PARTS[name + "_c"])
        sheet.alpha_composite(two, (i * 220, 220))
        pic.crop(pic.getbbox()).save(os.path.join(ART, f"{'pt2' if name in NEW else 'pt'}_{name}_packet.png"))
    if os.environ.get("PREVIEW"):
        sheet.save(os.environ["PREVIEW"])
