"""v4.66: Bubba's Bowling Bulb (bowling_bulb_original.png, already cut out), made small as mod-art/bowling_bulb.png, and the balls he
rolls, mod-art/bowling_ball_red.png / _blue / _yellow (drawn here in his colors, with his faces).
Run: python tools/pvz15/gen_bowling_bulb.py, then gen_modart.py"""
import os
from PIL import Image, ImageDraw, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
W = 86

art = Image.open(os.path.join(HERE, "bowling_bulb_original.png")).convert("RGBA")
art = art.crop(art.getbbox())
art.convert("RGBa").resize((W, round(art.height * W / art.width)), Image.LANCZOS).convert("RGBA").save(os.path.join(OUT, "bowling_bulb.png"))

UP = 8
BALLS = {   # size, dark, middle, light
    "red": (30, (150, 15, 25), (226, 38, 48), (255, 120, 120)),
    "blue": (40, (10, 30, 140), (28, 78, 232), (120, 170, 255)),
    "yellow": (54, (190, 110, 0), (250, 190, 10), (255, 235, 120)),
}
for name, (size, dark, middle, light) in BALLS.items():
    s = size * UP
    e = 2 * UP
    ball = Image.new("RGBA", (s, s), dark + (255,))
    d = ImageDraw.Draw(ball)
    d.ellipse((s * 0.02, s * 0.0, s * 0.92, s * 0.9), fill=middle + (255,))
    d.ellipse((s * 0.12, s * 0.10, s * 0.55, s * 0.45), fill=light + (255,))
    ball = ball.filter(ImageFilter.GaussianBlur(s * 0.06))
    d = ImageDraw.Draw(ball)
    d.ellipse((s * 0.17, s * 0.16, s * 0.33, s * 0.28), fill=(255, 255, 255, 255))
    face = (50, 10, 10, 255) if name != "blue" else (8, 12, 60, 255)
    d.ellipse((s * 0.40, s * 0.34, s * 0.52, s * 0.56), fill=face)
    d.ellipse((s * 0.66, s * 0.34, s * 0.78, s * 0.56), fill=face)
    d.ellipse((s * 0.55, s * 0.64, s * 0.65, s * 0.74), fill=face)
    mask = Image.new("L", (s, s), 0)
    ImageDraw.Draw(mask).ellipse((e, e, s - e, s - e), fill=255)
    out = Image.new("RGBA", (s, s), (0, 0, 0, 0))
    ImageDraw.Draw(out).ellipse((UP * 0.5, UP * 0.5, s - UP * 0.5, s - UP * 0.5), fill=(35, 12, 12, 255))
    out.paste(ball, (0, 0), mask)
    out.convert("RGBa").resize((size, size), Image.LANCZOS).convert("RGBA").save(os.path.join(OUT, f"bowling_ball_{name}.png"))
