"""v4.45: draws the Bigfoot Zombie's five gemstones for mod-art/ (cut stones seen from above, each its own shape).
Run: python tools/pvz15/gen_gems.py, then gen_modart.py"""
import math
import os
from PIL import Image, ImageDraw

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "mod-art")
SIZE, UP = 38, 8


def ring(points, rx, ry, turn=0.0):
    return [(math.cos(turn + 2 * math.pi * i / points) * rx, math.sin(turn + 2 * math.pi * i / points) * ry) for i in range(points)]


def gem(name, outline, inner, color):
    s = SIZE * UP
    im = Image.new("RGBA", (s, s), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)

    def at(p, k=1.0):
        return (s / 2 + p[0] * k * s / 2, s / 2 + p[1] * k * s / 2)

    def shade(f):
        return tuple(int(max(0, min(255, c * f if f <= 1 else c + (255 - c) * (f - 1)))) for c in color) + (255,)

    d.polygon([at(p) for p in outline], fill=shade(0.3))   # the dark rim
    n = len(outline)
    for i in range(n):
        a, b = outline[i], outline[(i + 1) % n]
        mx, my = (a[0] + b[0]) / 2, (a[1] + b[1]) / 2
        size = math.hypot(mx, my) or 1
        light = (-mx * 0.6 - my * 0.8) / size   # light from the top left
        d.polygon([at(a, 0.9), at(b, 0.9), at((b[0] * inner, b[1] * inner)), at((a[0] * inner, a[1] * inner))],
                  fill=shade(1.0 + 0.55 * light if light > 0 else 1.0 + 0.5 * light))
    d.polygon([at((p[0] * inner, p[1] * inner)) for p in outline], fill=shade(1.18))
    top = [(p[0] * inner, p[1] * inner) for p in outline]
    d.polygon([at((p[0] * 0.8 - 0.05, p[1] * 0.8 - 0.05)) for p in top if p[0] + p[1] <= 0.05] or [at(top[0])] * 3, fill=shade(1.5))
    x, y = at((-0.38, -0.42))
    for r, w in ((s * 0.13, s * 0.02), (s * 0.07, s * 0.035)):
        d.polygon([(x, y - r), (x + w, y), (x, y + r), (x - w, y)], fill=(255, 255, 255, 255))
        d.polygon([(x - r, y), (x, y + w), (x + r, y), (x, y - w)], fill=(255, 255, 255, 255))
    im.convert("RGBa").resize((SIZE, SIZE), Image.LANCZOS).convert("RGBA").save(os.path.join(OUT, f"gem_{name}.png"))


gem("ruby", ring(8, 0.97, 0.97, math.pi / 8), 0.55, (225, 25, 45))
gem("emerald", [(-0.45, -0.97), (0.45, -0.97), (0.75, -0.67), (0.75, 0.67), (0.45, 0.97), (-0.45, 0.97), (-0.75, 0.67), (-0.75, -0.67)],
    0.58, (20, 185, 80))
gem("sapphire", ring(16, 0.97, 0.75), 0.55, (35, 85, 235))
gem("topaz", [(0, -0.97), (0.55, -0.3), (0.72, 0.25), (0.5, 0.75), (0, 0.97), (-0.5, 0.75), (-0.72, 0.25), (-0.55, -0.3)], 0.55, (250, 165, 20))
gem("amethyst", ring(6, 0.97, 0.97, math.pi / 6), 0.55, (155, 50, 215))
