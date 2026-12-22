"""v4.51: Bubba's Bloom-o-rang, trimmed and scaled for mod-art/bloom_o_rang.png (tiny stray specks are left out), and her
boomerang, mod-art/bloom_o_rang_shot.png, drawn here in the colors of her petals.
Run: python tools/pvz15/gen_bloom_o_rang.py, then gen_modart.py"""
import math
import os
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "mod-art")
WIDTH = 86                      # about as wide as a Beeshooter
SHOT, UP = 40, 8                # the boomerang's size, and how much bigger it is drawn before shrinking
OUTLINE, CREAM, LIGHT, BAND = (0, 0, 0, 255), (204, 202, 157, 255), (255, 243, 220, 255), (201, 153, 49, 255)


def biggest_piece(im):
    """Only the plant itself: everything that touches the middle of the picture's drawing."""
    small = im.getchannel("A").resize((im.width // 4, im.height // 4), Image.BOX).point(lambda a: 255 if a > 8 else 0)
    px, (w, h) = small.load(), small.size
    seen, best = set(), []
    for y in range(h):
        for x in range(w):
            if px[x, y] == 0 or (x, y) in seen:
                continue
            piece, todo = [], [(x, y)]
            seen.add((x, y))
            while todo:
                cx, cy = todo.pop()
                piece.append((cx, cy))
                for nx, ny in ((cx + 1, cy), (cx - 1, cy), (cx, cy + 1), (cx, cy - 1)):
                    if 0 <= nx < w and 0 <= ny < h and px[nx, ny] and (nx, ny) not in seen:
                        seen.add((nx, ny))
                        todo.append((nx, ny))
            best = max(best, piece, key=len)
    xs, ys = [p[0] for p in best], [p[1] for p in best]
    return im.crop((min(xs) * 4, min(ys) * 4, max(xs) * 4 + 4, max(ys) * 4 + 4))


def premultiplied_resize(im, size):
    return im.convert("RGBa").resize(size, Image.LANCZOS).convert("RGBA")


def boomerang():
    s = SHOT * UP
    im = Image.new("RGBA", (s, s), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    middle = (s * 0.32, s * 0.50)
    tips = [(s * 0.80, s * 0.14), (s * 0.80, s * 0.86)]

    def arms(width, color, start=0.0, end=1.0, dx=0.0):
        for tx, ty in tips:
            for i in range(121):
                t = start + (end - start) * i / 120
                x = middle[0] + (tx - middle[0]) * t + dx
                y = middle[1] + (ty - middle[1]) * t - math.sin(t * math.pi) * (ty - middle[1]) * -0.18
                r = width * (1 - 0.22 * t)
                d.ellipse((x - r, y - r, x + r, y + r), fill=color)

    arms(s * 0.150, OUTLINE)
    arms(s * 0.110, CREAM)
    arms(s * 0.035, LIGHT, 0.0, 0.92, -s * 0.045)
    arms(s * 0.112, BAND, 0.66, 0.78)
    return im.resize((SHOT, SHOT), Image.LANCZOS)


def main():
    plant = biggest_piece(Image.open(os.path.join(HERE, "bloom_o_rang_original.webp")).convert("RGBA"))
    plant = premultiplied_resize(plant, (WIDTH, round(plant.height * WIDTH / plant.width)))
    plant.save(os.path.join(OUT, "bloom_o_rang.png"))
    boomerang().save(os.path.join(OUT, "bloom_o_rang_shot.png"))
    print(plant.size)


if __name__ == "__main__":
    main()
