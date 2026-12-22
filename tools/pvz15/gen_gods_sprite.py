# PvZ 1.5 (v4.07): Bubba's Scratch sprite (Sprite1.sprite3) for the Solar Pea and Lunar-shroom. Its six SVG costumes were
# rendered at 4x with Chromium into tools/pvz15/gods_sprite/*.png; this crops each (dropping stray specks far from the
# drawing) and scales them all by one factor per plant, so the costumes line up. New file names (v4.07) so older copies
# in the art folder are not used.
from PIL import Image
D = "tools/pvz15/gods_sprite/"

def runs(counts, gap=40):
    # the longest stretch of non-empty rows/columns, allowing small gaps
    best, cur, start, empty = (0, 0), None, 0, 0
    for i, c in enumerate(counts):
        if c > 0:
            if cur is None:
                cur = i
            empty = 0
            end = i
            if end - cur > best[1] - best[0]:
                best = (cur, end)
        elif cur is not None:
            empty += 1
            if empty > gap:
                cur = None
    return best

def crop(im):
    a = im.getchannel("A").point(lambda v: 255 if v > 100 else 0)
    w, h = im.size
    px = a.load()
    cols = [sum(1 for y in range(0, h, 2) if px[x, y]) for x in range(w)]
    rows = [sum(1 for x in range(0, w, 2) if px[x, y]) for y in range(h)]
    x0, x1 = runs(cols)
    y0, y1 = runs(rows)
    return im.crop((x0, y0, x1 + 1, y1 + 1))

def make(names, out, tall_name, tall):
    ims = {n: crop(Image.open(D + n + ".png").convert("RGBA")) for n in names}
    k = tall / ims[tall_name].height
    for n, im in ims.items():
        im = im.resize((max(1, round(im.width * k)), max(1, round(im.height * k))), Image.LANCZOS)
        im.save("mod-art/%s.png" % out[n])
        print(out[n], im.size)

make(["SOLAR", "FIGHT_SUN", "BUFFED"], {"SOLAR": "solar_pea_b", "FIGHT_SUN": "solar_pea_b_fight", "BUFFED": "solar_pea_b_buffed"}, "SOLAR", 82)
make(["LUNAR", "FIGHT_MOON", "SLEEP"], {"LUNAR": "lunar_shroom_b", "FIGHT_MOON": "lunar_shroom_b_fight", "SLEEP": "lunar_shroom_b_sleep"}, "LUNAR", 72)

# v4.10: Bubba's own Fire Pea (Sprite11.sprite3: NORMAL, BUFFED, THEM FIGHTING, WATERED), rendered the same way as FP_*.png.
# She replaces the old fire_pea.png, which wasn't Bubba's. 80 tall like a Peashooter.
make(["FP_NORMAL", "FP_BUFFED", "FP_FIGHT", "FP_WATERED"],
     {"FP_NORMAL": "fire_pea_b", "FP_BUFFED": "fire_pea_b_buffed", "FP_FIGHT": "fire_pea_b_fight", "FP_WATERED": "fire_pea_b_watered"},
     "FP_NORMAL", 80)

# v4.15: Bubba's vines (Sprite12.sprite3: PEA, PEAON, HOLY, HOLYON; "placeholder" skipped), rendered at 4x with
# Chromium into tools/pvz15/vines_sprite/. PEA / HOLY are a vine alone on a square, PEAON / HOLYON on a plant (HOLYON
# has a glow rising from it). One scale for all four (72 wide for the plain vine), so they line up at the bottom.
V = "tools/pvz15/vines_sprite/"
vines = {n: Image.open(V + n + ".png").convert("RGBA") for n in ["PEA", "PEAON", "HOLY", "HOLYON"]}
vines = {n: im.crop(im.getbbox()) for n, im in vines.items()}
k = 72 / vines["PEA"].width
for n, out in {"PEA": "pea_vine_b", "PEAON": "pea_vine_b_on", "HOLY": "holy_vine_b", "HOLYON": "holy_vine_b_on"}.items():
    im = vines[n]
    im = im.resize((max(1, round(im.width * k)), max(1, round(im.height * k))), Image.LANCZOS)
    im.save("mod-art/%s.png" % out)
    print(out, im.size)
