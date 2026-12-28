"""v5.35: the three cousin pults (CousinPults.h) and what they lob.
Pumpkin-pult and Cantaloupe-pult are Bubba's own drawings, *_pult_original.webp; their shots are the fruit in the basket, cut out.
Popcorn-pult (popcorn_pult.svg) is a stand-in Claude drew until Bubba draws one. It needs node and Playwright to render.
Run: python tools/pvz15/gen_cousin_pults.py, then gen_modart.py. (A new picture needs a new file name.)"""
import os
import subprocess
import tempfile
from PIL import Image, ImageChops, ImageDraw, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
ART = os.path.join(HERE, "..", "..", "mod-art")


def save(im, name, tall=None, wide=None):
    im = im.crop(im.getchannel("A").point(lambda a: 255 if a > 8 else 0).getbbox())
    size = (round(im.width * tall / im.height), tall) if tall else (wide, round(im.height * wide / im.width))
    im = im.convert("RGBa").resize(size, Image.LANCZOS).convert("RGBA")
    im.save(os.path.join(ART, name + ".png"))
    print(name, im.size)


def cut_white(im):
    """The white around the drawing, from the corner in; the white inside it stays."""
    im = im.convert("RGB")
    key = (255, 0, 255)
    flood = im.copy()
    ImageDraw.floodfill(flood, (0, 0), key, thresh=90)
    mask = ImageChops.difference(flood, Image.new("RGB", im.size, key)).convert("L").point(lambda v: 255 if v else 0)
    mask = mask.filter(ImageFilter.MinFilter(3)).filter(ImageFilter.GaussianBlur(0.8))
    im = im.convert("RGBA")
    im.putalpha(mask)
    return im


def fruit(im, points, origin, scale, outline, width):
    """The fruit inside `points` (in a zoomed crop), with its outline closed where the basket hid it."""
    big = 4
    points = [((x / scale + origin[0]) * big, (y / scale + origin[1]) * big) for x, y in points]
    im = im.convert("RGBA").resize((im.width * big, im.height * big), Image.LANCZOS)
    # a smooth curve through the points
    curve = []
    n = len(points)
    for i in range(n):
        p0, p1, p2, p3 = (points[(i + k) % n] for k in (-1, 0, 1, 2))
        for s in range(16):
            t = s / 16
            curve.append(tuple(0.5 * (2 * p1[a] + (p2[a] - p0[a]) * t + (2 * p0[a] - 5 * p1[a] + 4 * p2[a] - p3[a]) * t * t +
                                      (3 * p1[a] - p0[a] - 3 * p2[a] + p3[a]) * t ** 3) for a in (0, 1)))
    mask = Image.new("L", im.size, 0)
    ImageDraw.Draw(mask).polygon(curve, fill=255)
    out = Image.new("RGBA", im.size, (0, 0, 0, 0))
    out.paste(im, (0, 0), mask)
    pen = ImageDraw.Draw(out)
    r = width * big / 2
    for x, y in curve:
        pen.ellipse((x - r, y - r, x + r, y + r), fill=outline)
    pen.line(curve + curve[:1], fill=outline, width=round(r * 2))
    return out


pumpkin = Image.open(os.path.join(HERE, "pumpkin_pult_original.webp"))
save(cut_white(pumpkin), "pumpkin_pult", tall=80)
save(fruit(pumpkin, [(82, 330), (120, 230), (190, 172), (265, 166), (340, 176), (430, 176), (510, 212), (580, 250), (620, 330), (615, 410), (565, 480),
                     (450, 512), (330, 512), (210, 502), (120, 440)], (140, 290), 3, (68, 8, 4, 255), 9), "pumpkin_pult_shot", wide=44)

melon = Image.open(os.path.join(HERE, "cantaloupe_pult_original.webp"))
save(melon.convert("RGBA"), "cantaloupe_pult", tall=80)
save(fruit(melon, [(96, 310), (112, 220), (165, 158), (250, 134), (350, 160), (450, 230), (530, 320), (580, 430), (560, 495), (480, 535), (370, 556),
                   (260, 552), (180, 505), (120, 420)], (10, 60), 784 / 115, (92, 62, 8, 255), 2.2), "cantaloupe_pult_shot", wide=46)

with tempfile.TemporaryDirectory() as tmp:
    svg = open(os.path.join(HERE, "popcorn_pult.svg"), encoding="utf-8").read()
    defs = svg[svg.index("<defs>"):svg.index("</defs>") + 7]
    pages = {"popcorn_pult": svg,
             "popcorn_pult_shot": '<svg xmlns="http://www.w3.org/2000/svg" viewBox="-10 -10 120 120" width="960" height="960">' + defs + '<use href="#corn"/></svg>'}
    js = "const {chromium}=require('playwright');(async()=>{const b=await chromium.launch();const p=await b.newPage({viewport:{width:1440,height:1320}});"
    for name, text in pages.items():
        path = os.path.join(tmp, name + ".html")
        with open(path, "w", encoding="utf-8") as f:
            f.write('<body style="margin:0;background:transparent">' + text)
        js += "await p.goto('file://%s');await p.screenshot({path:'%s',omitBackground:true});" % (path, path[:-5] + ".png")
    subprocess.run(["node", "-e", js + "await b.close()})()"], check=True)
    save(Image.open(os.path.join(tmp, "popcorn_pult.png")).convert("RGBA"), "popcorn_pult_draft", tall=80)
    save(Image.open(os.path.join(tmp, "popcorn_pult_shot.png")).convert("RGBA"), "popcorn_pult_shot", wide=34)
