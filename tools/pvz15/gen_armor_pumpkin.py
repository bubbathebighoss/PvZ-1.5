"""PvZ 1.5 (v5.45): the Armor Pumpkin, from Bubba's own picture and sprite sheet.

armor_pumpkin_original.webp is the whole plant, armor_pumpkin_sprites_original.webp has his parts: the cracked plates and
the magnet's sparks. Writes to mod-art/:
  armor_pumpkin.png             whole, for the seed packet and the Almanac
  armor_pumpkin_back.png        the back of the ring, drawn behind the plants inside
  armor_pumpkin_front_1..3.png  the front, drawn over them: whole, cracked, more cracked
  armor_pumpkin_spark_0..3.png  sparks between the two magnets
All but the first have the same size, so they go on the same spot.

Run: python tools/pvz15/gen_armor_pumpkin.py   (needs Pillow, numpy), then gen_modart.py
"""
from pathlib import Path

import numpy as np
from PIL import Image, ImageChops, ImageDraw, ImageFilter

HERE = Path(__file__).resolve().parent
OUT = HERE.parent.parent / "mod-art"

CROP = (8, 300, 1000, 708)   # of the whole picture
WIDTH = 176                  # a bit wider than its two tiles, like a Pumpkin
SHEET_SCALE = 2.24           # the parts on the sheet are this much smaller than in the picture

# (box on the sheet, where its corner goes in the picture)
BLUE_BODY = ((0, 688, 180, 850), (84, 411))
RED_BODY = ((188, 690, 354, 846), (552, 408))
BLUE_PLATE_AT = (63, 416)
RED_PLATE_AT = (667, 412)
BLUE_PLATES = [(0, 870, 146, 1000), (565, 722, 711, 852), (714, 870, 860, 1000)]   # whole, cracked, more cracked
RED_PLATES = [(350, 870, 476, 1000), (587, 870, 713, 1000), (729, 722, 855, 852)]

# everything on or under this line is the front, and the leaves at both ends
FRONT = [(0, 380), (70, 380), (92, 428), (310, 434), (345, 420), (400, 412), (505, 428), (545, 428), (640, 410),
         (700, 412), (775, 426), (840, 420), (925, 440), (1000, 440), (1000, 1000), (0, 1000)]
LEAVES = [[(40, 300), (110, 300), (175, 400), (175, 446), (110, 446), (40, 420)],
          [(795, 340), (1000, 340), (1000, 470), (930, 470), (900, 432), (840, 440), (795, 440)]]

SPARK_ROWS = [385, 458, 512, 556, 610, 662]
SPARKS = [(10, 367, 52, 395), (12, 453, 58, 482), (10, 500, 62, 530), (218, 501, 283, 529), (74, 453, 128, 482)]


def premultiplied(img):
    a = np.asarray(img.convert("RGBA")).astype(np.float32)
    a[..., :3] *= a[..., 3:] / 255
    return Image.merge("RGBA", [Image.fromarray(np.clip(a[..., i] + 0.5, 0, 255).astype(np.uint8)) for i in range(4)])


def shrink(img, size):
    a = np.asarray(premultiplied(img).resize(size, Image.LANCZOS)).astype(np.float32)
    a[..., :3] = np.where(a[..., 3:] > 0, a[..., :3] * 255 / np.maximum(a[..., 3:], 1), 0)
    return Image.fromarray(np.clip(a + 0.5, 0, 255).astype(np.uint8), "RGBA")


def part(sheet, box):
    p = sheet.crop(box)
    return p.resize((round(p.width * SHEET_SCALE), round(p.height * SHEET_SCALE)), Image.BICUBIC)


def polygon(size, points):
    m = Image.new("L", size, 0)
    ImageDraw.Draw(m).polygon(points, fill=255)
    return m


def masked(img, mask):
    out = img.copy()
    out.putalpha(Image.fromarray((np.asarray(img.getchannel("A")).astype(np.uint16) * np.asarray(mask) // 255).astype(np.uint8)))
    return out


def cracked(picture, sheet, stage):
    """The picture with both plates changed for the ones of that stage."""
    out = picture.copy()
    for (body, body_at), plates, at in ((BLUE_BODY, BLUE_PLATES, BLUE_PLATE_AT), (RED_BODY, RED_PLATES, RED_PLATE_AT)):
        plate = Image.new("RGBA", picture.size, (0, 0, 0, 0))
        plate.alpha_composite(part(sheet, plates[stage]), at)
        whole = Image.new("L", picture.size, 0)
        whole.paste(part(sheet, plates[0]).getchannel("A"), at)
        gone = (np.asarray(whole) > 60) & (np.asarray(plate.getchannel("A")) < 200)
        under = Image.new("RGBA", picture.size, (0, 0, 0, 0))
        under.alpha_composite(part(sheet, body), body_at)
        # where a piece broke off, the body shows; the rest of the picture stays as Bubba drew it
        out.paste(under, (0, 0), Image.fromarray((gone * 255).astype(np.uint8)))
        out.alpha_composite(plate)
    for leaf in LEAVES:
        out.alpha_composite(masked(picture, green(picture, polygon(picture.size, leaf))))
    return out


def green(picture, mask):
    a = np.asarray(picture).astype(np.int16)
    leafy = (a[..., 1] > a[..., 0] + 12) & (a[..., 1] > a[..., 2] + 12)
    m = Image.fromarray((leafy * 255).astype(np.uint8)).filter(ImageFilter.MaxFilter(9))
    return Image.fromarray(np.minimum(np.asarray(m), np.asarray(mask)))


def main():
    picture = Image.open(HERE / "armor_pumpkin_original.webp").convert("RGBA")
    sheet = Image.open(HERE / "armor_pumpkin_sprites_original.webp").convert("RGBA")
    size = (WIDTH, round((CROP[3] - CROP[1]) * WIDTH / (CROP[2] - CROP[0])))
    front = polygon(picture.size, FRONT)
    for leaf in LEAVES:
        front = ImageChops.lighter(front, green(picture, polygon(picture.size, leaf)))

    def save(img, name):
        shrink(img.crop(CROP), size).save(OUT / f"{name}.png")

    save(picture, "armor_pumpkin")
    back = masked(picture, front.point(lambda v: 255 - v).filter(ImageFilter.MaxFilter(9)))
    save(back, "armor_pumpkin_back")
    for stage in range(3):
        whole = picture if stage == 0 else cracked(picture, sheet, stage)
        save(masked(whole, front), f"armor_pumpkin_front_{stage + 1}")
    for frame in range(4):
        sparks = Image.new("RGBA", picture.size, (0, 0, 0, 0))
        for row, y in enumerate(SPARK_ROWS):
            if row == 0 or (row + frame) % 2:   # the first row is on the back of the ring
                continue
            spark = part(sheet, SPARKS[(row * 2 + frame) % len(SPARKS)])
            sparks.alpha_composite(spark, (512 - spark.width // 2 + (frame * 7 + row * 5) % 13 - 6, y - spark.height // 2))
        save(sparks, f"armor_pumpkin_spark_{frame}")
    print("size", size)


if __name__ == "__main__":
    main()
