"""PvZ 1.5: build src/Lawn/ZombieLabImage.h from the Zombie Lab picture (Bubba, v3.92).

Usage (from the repo root):  python tools/pvz15/gen_zombielab.py tools/pvz15/zombie_lab.jpg

The picture's 10x5 lab floor; see GRID_X below. It is
scaled so one tile is one lawn tile (80 x 100), saved as a JPEG and embedded. The game draws it
with its top-left at ZOMBIE_LAB_IMAGE_X, ZOMBIE_LAB_IMAGE_Y (Cheats.cpp), which this prints.
"""
import io
import os
import sys
from PIL import Image

# The lab floor is 10 x 5 tiles of 31.1 x 37.8 px from (97.3, 40). Its first column goes under the lawn mowers, so the
# lawn's column 0 is the picture's second column.
GRID_X, GRID_Y, TILE_W, TILE_H = 128.4, 40.0, 31.1, 37.8

im = Image.open(sys.argv[1]).convert("RGB")
sx, sy = 80.0 / TILE_W, 100.0 / TILE_H
size = (round(im.width * sx), round(im.height * sy))
big = im.resize(size, Image.LANCZOS)
buf = io.BytesIO()
big.save(buf, "JPEG", quality=90)
data = buf.getvalue()
print("scaled to", size, "image top-left goes at", round(40 - GRID_X * sx), round(80 - GRID_Y * sy), "bytes", len(data))

out = os.path.join("src", "Lawn", "ZombieLabImage.h")
with open(out, "w", newline="\n") as f:
    f.write("// PvZ 1.5: the Zombie Lab lawn picture (JPEG), written to userdata and loaded at runtime\n")
    f.write("// Made by tools/pvz15/gen_zombielab.py\n#pragma once\n#include <cstddef>\n")
    f.write("static const unsigned char kZombieLabJpg[] = {\n")
    for i in range(0, len(data), 24):
        f.write(",".join(str(b) for b in data[i:i + 24]) + ",\n")
    f.write("};\nstatic const size_t kZombieLabJpgSize = sizeof(kZombieLabJpg);\n")
print("wrote", out)
