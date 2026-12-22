# PvZ 1.5 (v4.05): the Solar Pea's yellow beam picture -> mod-art/solar_beam.png
# (Bubba: "give him a yellow beam image"). 128x32, seamless left to right so it can be tiled down the lane;
# a white-hot middle, yellow glow, orange edges, with soft waves of light running along it.
import math
from PIL import Image
W, H = 128, 32
im = Image.new("RGBA", (W, H))
px = im.load()
for x in range(W):
    a = 2 * math.pi * x / W
    wave = 0.5 + 0.25 * math.sin(a * 2) + 0.15 * math.sin(a * 5 + 1.3) + 0.1 * math.sin(a * 9 + 0.4)
    for y in range(H):
        d = abs(y - (H - 1) / 2) / (H / 2)            # 0 middle, 1 edge
        core = max(0.0, 1 - d / 0.28)
        glow = math.exp(-(d / (0.45 + 0.12 * wave)) ** 2)
        r = 255
        g = int(150 + 100 * glow + 5 * core)
        b = int(20 + 60 * glow * glow + 175 * core)
        alpha = int(255 * min(1.0, glow * (0.75 + 0.25 * wave) + core))
        px[x, y] = (r, min(255, g), min(255, b), alpha)
im.save("mod-art/solar_beam.png")
print(im.size)
