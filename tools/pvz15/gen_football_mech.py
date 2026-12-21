# PvZ 1.5 (v3.47): Bubba's Football Mech picture (already transparent). Trims it and scales it to 150 wide as
# mod-art/football_mech.png. Run gen_modart.py after it.
from PIL import Image
import os
here = os.path.dirname(os.path.abspath(__file__))
im = Image.open(os.path.join(here, 'football_mech_original.webp')).convert('RGBA')
im = im.crop(im.getchannel('A').getbbox())
w = 150
im = im.resize((w, round(im.height * w / im.width)), Image.LANCZOS)
im.save(os.path.join(here, '..', '..', 'mod-art', 'football_mech.png'))
print(im.size)
