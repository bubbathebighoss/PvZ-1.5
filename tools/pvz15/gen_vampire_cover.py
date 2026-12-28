"""v4.51 (Bubba): the Vampire Zombie covering his face in the sun, mod-art/vampire_cover_0..1.png, put together from his own
picture: his two arms, turned up so his hands are over his eyes, and his suit where they were hanging.
Run after gen_vampire.py: python tools/pvz15/gen_vampire_cover.py, then gen_modart.py"""
import os
from PIL import Image, ImageChops, ImageDraw, ImageFilter

ART = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "mod-art")
UP = 4                                              # worked on 4x as big, so turning the arms stays smooth
# outlines of his arms in vampire_3.png, shoulder to fingers
FAR_ARM = [(24, 53), (27, 53), (31, 62), (34, 69), (34, 77), (31, 80), (32, 97), (29, 97), (22, 91), (21, 80), (21, 69)]
NEAR_ARM = [(39, 46), (42, 47), (46, 57), (45, 80), (47, 90), (43, 98), (36, 95), (34, 91), (33, 97), (30, 96), (31, 82), (33, 72), (39, 63)]


def arm(im, outline):
    mask = Image.new("L", (im.width * UP, im.height * UP), 0)
    ImageDraw.Draw(mask).polygon([(x * UP, y * UP) for x, y in outline], fill=255)
    big = im.convert("RGBa").resize(mask.size, Image.BICUBIC).convert("RGBA")
    mask = mask.filter(ImageFilter.GaussianBlur(1.5))
    big.putalpha(ImageChops.multiply(big.getchannel("A"), mask))
    return big.crop((min(p[0] for p in outline) * UP - 4, min(p[1] for p in outline) * UP - 4,
                     max(p[0] for p in outline) * UP + 4, max(p[1] for p in outline) * UP + 4)), mask


def main():
    im = Image.open(os.path.join(ART, "vampire_3.png")).convert("RGBA")
    near, near_mask = arm(im, NEAR_ARM)
    far, far_mask = arm(im, FAR_ARM)

    # his suit where the arms were hanging: a piece of his cape, twice
    suit = Image.new("RGBA", im.size, (0, 0, 0, 0))
    cloth = im.crop((47, 38, 67, 60))
    for y in range(44, 104, 22):
        for x in range(18, 58, 20):
            suit.paste(cloth if (x // 20 + y // 22) % 2 else cloth.transpose(Image.FLIP_LEFT_RIGHT), (x, y))
    hide = ImageChops.lighter(near_mask, far_mask).filter(ImageFilter.MaxFilter(5)).resize(im.size, Image.LANCZOS)
    body = im.copy()
    body.paste(suit, (0, 0), hide)
    body.putalpha(im.getchannel("A"))

    for i in range(2):
        big = Image.new("RGBA", ((im.width + 12) * UP, im.height * UP), (0, 0, 0, 0))      # 6 px more on both sides, for the far hand
        big.alpha_composite(body.convert("RGBa").resize((im.width * UP, im.height * UP), Image.BICUBIC).convert("RGBA"), (6 * UP, 0))
        for piece, middle, turn in ((far, (14, 37), 16), (near, (32, 39), 4)):
            piece = piece.transpose(Image.FLIP_TOP_BOTTOM).rotate(turn + i * 2, Image.BICUBIC, expand=True)
            # a dark edge, like the rest of him
            edge = Image.new("RGBA", piece.size, (14, 18, 28, 255))
            edge.putalpha(piece.getchannel("A").filter(ImageFilter.MaxFilter(7)).filter(ImageFilter.GaussianBlur(1)))
            edge.alpha_composite(piece)
            big.alpha_composite(edge, (middle[0] * UP - piece.width // 2, (middle[1] + i) * UP - piece.height // 2))
        big.convert("RGBa").resize((im.width + 12, im.height), Image.LANCZOS).convert("RGBA").save(os.path.join(ART, f"vampire_cover_{i}.png"))


if __name__ == "__main__":
    main()
