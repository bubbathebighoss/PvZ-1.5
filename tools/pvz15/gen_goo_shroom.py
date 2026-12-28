"""v5.32: the Goo-shroom from Bubba's own Scratch sprite, tools/pvz15/goo_shroom_original.sprite3 (costumes: costume3 = normal,
scare, sleep), and his goo, goo_ball_original.svg. All were rendered at 6x with Chromium into goo_shroom_sprite/. One scale for the
three, so they line up. Run: python tools/pvz15/gen_goo_shroom.py, then gen_modart.py. (New pictures need new file names.)"""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
TALL = 80       # the normal pose
BALL = 24       # the goo's width


def load(name):
    im = Image.open(os.path.join(HERE, "goo_shroom_sprite", name + ".png")).convert("RGBA")
    return im.crop(im.getbbox())


def save(im, k, name):
    im = im.resize((round(im.width * k), round(im.height * k)), Image.LANCZOS)
    im.save(os.path.join(OUT, name + ".png"))
    print(name, im.size)


scale = TALL / load("normal").height
for pose, out in (("normal", "goo_shroom"), ("scared", "goo_shroom_scared"), ("sleep", "goo_shroom_sleep")):
    save(load(pose), scale, out)
ball = load("ball")
save(ball, BALL / ball.width, "goo_ball")
