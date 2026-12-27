"""v5.41: pictures of what titan_rig_test.cpp prints, one GIF for each titan, 3 times as big. See that file."""
import os
import sys
import cv2
import numpy as np
from PIL import Image

ART = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "mod-art")
OUT, BIG, W, H = sys.argv[1], 3, 190, 170
art, frames = {}, {}
for line in sys.stdin:
    clip, i, pic, *n = line.split()
    x, y, w, h = map(int, n[:4])
    a, b, c, d, tx, ty = map(float, n[4:])
    if pic not in art:
        p = np.array(Image.open(os.path.join(ART, pic + ".png"))).astype(np.float32)
        p[..., :3] *= p[..., 3:] / 255
        art[pic] = p
    f = frames.setdefault(clip, {}).setdefault(int(i), np.dstack([np.full((H * BIG, W * BIG), v, np.float32) for v in (92, 160, 60)]))
    m = np.array([[a, b, tx + 15 - a * w / 2 - b * h / 2], [c, d, ty + 72 - c * w / 2 - d * h / 2]]) * BIG
    q = cv2.warpAffine(art[pic][y:y + h, x:x + w], m, (W * BIG, H * BIG), flags=cv2.INTER_LINEAR)
    f[:] = q[..., :3] + f * (1 - q[..., 3:] / 255)
for clip, fs in frames.items():
    ims = [Image.fromarray(fs[i].clip(0, 255).astype(np.uint8)) for i in sorted(fs)]
    ims[0].save(os.path.join(OUT, clip + ".gif"), save_all=True, append_images=ims[1:], duration=40, loop=0)
    sheet = Image.new("RGB", (W * BIG * 4, H * BIG * 3))
    for k in range(12):
        sheet.paste(ims[k * len(ims) // 12], (k % 4 * W * BIG, k // 4 * H * BIG))
    sheet.save(os.path.join(OUT, clip + "_sheet.png"))
