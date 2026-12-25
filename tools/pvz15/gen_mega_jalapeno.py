"""v4.48: draws the fire behind the Mega Jalapeno, mod-art/mega_jalapeno_fire.png: a plus of flames, since he burns his row
and his column. Run: python tools/pvz15/gen_mega_jalapeno.py, then gen_modart.py"""
import math
import os
from PIL import Image, ImageDraw, ImageFilter

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "mod-art", "mega_jalapeno_fire.png")
SIZE, UP = 104, 6
# how far each layer reaches along the plus, how far between its arms, and its color
LAYERS = ((0.98, 0.56, (214, 40, 12, 255)), (0.80, 0.46, (250, 122, 18, 255)), (0.60, 0.35, (255, 208, 64, 255)))


def main():
    s = SIZE * UP
    im = Image.new("RGBA", (s, s), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    for reach, waist, color in LAYERS:
        points = []
        for i in range(720):
            a = 2 * math.pi * i / 720
            arm = abs(math.cos(2 * a)) ** 5                                  # 1 along the row and the column
            lick = 0.5 + 0.5 * math.sin(a * 12 + 0.9 * math.sin(a * 4))      # small flames all around
            r = (waist + (reach - waist) * arm) * (0.86 + 0.14 * lick)
            bend = a + 0.10 * math.sin(r * 9)                                # they curl a little
            points.append((s / 2 + math.cos(bend) * r * s / 2, s / 2 + math.sin(bend) * r * s / 2))
        d.polygon(points, fill=color)
    im = im.resize((SIZE, SIZE), Image.LANCZOS)
    glow = im.filter(ImageFilter.GaussianBlur(3))
    glow.alpha_composite(im)
    glow.save(OUT)


if __name__ == "__main__":
    main()
