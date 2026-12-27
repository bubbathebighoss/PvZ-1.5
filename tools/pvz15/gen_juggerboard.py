"""v5.39: Juggerboard, put together from Bubba's own drawings until there is one of him: the Jugger-nut (whole, cracked, more
cracked) under the Brood-shroom's cap, with the Brood-shroom's spouts on him.
  juggerboard_1..3
Run: python tools/pvz15/gen_juggerboard.py, then gen_modart.py (needs opencv-python and scipy)"""
import os
import numpy as np
from PIL import Image
import gen_nut_titans as titans      # (makes the other nut titans' pictures again too)

HERE = os.path.dirname(os.path.abspath(__file__))
brood = Image.open(os.path.join(HERE, "brood_shroom_original.webp")).convert("RGBA")

# around each part, just outside its black outline
CAP = [(0, 0), (600, 0), (600, 170), (520, 236), (474, 238), (466, 222), (448, 202), (430, 191), (404, 180), (372, 165), (345, 157), (312, 161), (284, 170), (258, 182),
       (238, 198), (226, 214), (205, 226), (190, 262), (165, 292), (125, 311), (60, 312), (0, 300)]
LEFT = [(128, 262), (135, 235), (160, 212), (190, 202), (215, 209), (223, 235), (216, 268), (196, 290), (180, 296), (177, 306),
        (180, 326), (172, 350), (162, 366), (138, 369), (118, 350), (116, 322), (124, 298), (134, 290)]
SNOUT = [(206, 300), (212, 274), (232, 258), (262, 253), (292, 257), (312, 242), (340, 232), (368, 232), (402, 222), (430, 230), (446, 252), (449, 284), (436, 306),
         (404, 312), (360, 315), (331, 312), (326, 330), (304, 350), (268, 351), (232, 340), (214, 322)]
RIGHT = [(430, 312), (446, 292), (446, 262), (456, 240), (478, 230), (496, 238), (502, 262), (518, 282), (520, 312), (504, 332), (490, 346), (466, 351), (440, 347), (442, 330)]
SCALE = 0.84
# where each one's picture goes, before SCALE
AT = {"cap": (0, 0), "left": (-26, 24), "snout": (16, 72), "right": (32, 24)}
NUT_AT = (30, 24)
SIZE = (506, 424)

parts = {}
for name, poly in (("cap", CAP), ("left", LEFT), ("snout", SNOUT), ("right", RIGHT)):
    parts[name] = titans.resized(titans.cut(brood, poly), brood.width * SCALE, brood.height * SCALE)


def put(canvas, name):
    # paste a part that may start left of the canvas
    x, y = (round(v * SCALE) for v in AT[name])
    layer = Image.new("RGBA", canvas.size)
    layer.paste(parts[name], (x, y))
    canvas.alpha_composite(layer)


# nothing of the nut (or his leaves) sticks out above the cap
cap = np.array(parts["cap"])[..., 3] > 128
above = np.zeros((SIZE[1], SIZE[0]), bool)
for x in range(min(cap.shape[1], SIZE[0])):
    ys = np.nonzero(cap[:, x])[0]
    if len(ys):
        above[:ys[0] + 3, x] = True

for i, n in enumerate(titans.nuts(), 1):
    body = Image.new("RGBA", SIZE)
    titans.paste(body, n, *NUT_AT)
    a = np.array(body)
    a[above] = 0
    body = Image.fromarray(a, "RGBA")
    for name in ("left", "right", "cap", "snout"):
        put(body, name)
    titans.save(body, "juggerboard_%d" % i, SIZE[0] * titans.SCALE * 0.93)   # as tall as the Jugger-nut
