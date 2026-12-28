"""PvZ 1.5 (v5.08): Bubba's Jicamagicker (jicamagicker_original.webp, already transparent) -> mod-art/jicamagicker.png, 82 tall."""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
HEIGHT = 82

im = Image.open(os.path.join(HERE, 'jicamagicker_original.webp')).convert('RGBA')
im = im.crop(im.getbbox())
im = im.convert('RGBa').resize((round(im.width * HEIGHT / im.height), HEIGHT), Image.LANCZOS).convert('RGBA')
im.save(os.path.join(HERE, '..', '..', 'mod-art', 'jicamagicker.png'))
