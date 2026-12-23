"""v4.66: Bubba's Bowling Bulb (bowling_bulb_original.png, already cut out), made small as mod-art/bowling_bulb.png, and the balls he
rolls, mod-art/bowling_ball_red.png / _blue / _yellow (drawn here in his colors, with his faces).
v4.68: the same for Bubba's Mega Bowling Bulb (mega_bowling_bulb_original.png) and his seven balls, mega_ball_<color>.png.
Run: python tools/pvz15/gen_bowling_bulb.py, then gen_modart.py"""
import os
from PIL import Image, ImageDraw, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")


def plant(source, name, width):
    art = Image.open(os.path.join(HERE, source)).convert("RGBA")
    # what's almost see-through around it is left over from cutting it out
    art.putalpha(art.getchannel("A").point(lambda a: 0 if a < 60 else a))
    art = art.crop(art.getbbox())
    art.convert("RGBa").resize((width, round(art.height * width / art.width)), Image.LANCZOS).convert("RGBA").save(os.path.join(OUT, name))


plant("bowling_bulb_original.png", "bowling_bulb.png", 86)
plant("mega_bowling_bulb_original.png", "mega_bowling_bulb.png", 100)

UP = 8
BIG = [(0.33, 0.42, 0.17, 0.17), (0.72, 0.38, 0.07, 0.08), (0.62, 0.62, 0.04, 0.04)]   # the Mega's big hole and two small ones
TWO = [(0.46, 0.45, 0.06, 0.11), (0.72, 0.45, 0.06, 0.11), (0.60, 0.69, 0.05, 0.05)]   # two eyes and a mouth
BALLS = {   # size, dark, middle, light, holes, face (middle x and y, half width and height)
    "bowling_ball_red": (30, (150, 15, 25), (226, 38, 48), (255, 120, 120), (50, 10, 10), TWO),
    "bowling_ball_blue": (40, (10, 30, 140), (28, 78, 232), (120, 170, 255), (8, 12, 60), TWO),
    "bowling_ball_yellow": (54, (190, 110, 0), (250, 190, 10), (255, 235, 120), (50, 10, 10), TWO),
    "mega_ball_teal": (28, (15, 125, 115), (75, 215, 160), (165, 250, 215), (0, 50, 40), TWO),
    "mega_ball_blue": (34, (0, 25, 170), (30, 105, 245), (130, 215, 255), (0, 12, 75), TWO),
    "mega_ball_orange": (40, (190, 95, 0), (255, 170, 15), (255, 225, 110), (65, 12, 0), BIG),
    "mega_ball_red": (46, (120, 5, 0), (240, 20, 15), (255, 140, 130), (50, 0, 0), BIG),
    "mega_ball_purple": (52, (45, 0, 140), (105, 10, 250), (180, 140, 255), (35, 0, 70), TWO),
    "mega_ball_green": (58, (95, 160, 0), (175, 232, 60), (225, 255, 160), (60, 110, 0), BIG),
    "mega_ball_pink": (66, (120, 0, 120), (250, 25, 235), (255, 170, 230), (120, 0, 75), BIG),
}
for name, (size, dark, middle, light, hole, face) in BALLS.items():
    s = size * UP
    e = 2 * UP
    ball = Image.new("RGBA", (s, s), dark + (255,))
    d = ImageDraw.Draw(ball)
    d.ellipse((s * 0.02, s * 0.0, s * 0.92, s * 0.9), fill=middle + (255,))
    d.ellipse((s * 0.12, s * 0.10, s * 0.55, s * 0.45), fill=light + (255,))
    ball = ball.filter(ImageFilter.GaussianBlur(s * 0.06))
    d = ImageDraw.Draw(ball)
    d.ellipse((s * 0.17, s * 0.13, s * 0.33, s * 0.24), fill=(255, 255, 255, 255))
    for x, y, w, h in face:
        d.ellipse((s * (x - w), s * (y - h), s * (x + w), s * (y + h)), fill=hole + (255,))
    mask = Image.new("L", (s, s), 0)
    ImageDraw.Draw(mask).ellipse((e, e, s - e, s - e), fill=255)
    out = Image.new("RGBA", (s, s), (0, 0, 0, 0))
    ImageDraw.Draw(out).ellipse((UP * 0.5, UP * 0.5, s - UP * 0.5, s - UP * 0.5), fill=(35, 12, 12, 255))
    out.paste(ball, (0, 0), mask)
    out.convert("RGBa").resize((size, size), Image.LANCZOS).convert("RGBA").save(os.path.join(OUT, name + ".png"))
