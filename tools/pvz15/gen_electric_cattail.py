# PvZ 1.5 (v3.24): Bubba's Electric Cattail. Makes mod-art/electric_cattail.png (the plant, 80 tall) and
# mod-art/electric_cattail_almanac.png (Bubba's Chinese Almanac text, drawn as a picture because the game's
# fonts have no Chinese letters). Needs Pillow and the WenQuanYi Zen Hei font. Run gen_modart.py after it.
from PIL import Image, ImageDraw, ImageFont
import os
here = os.path.dirname(os.path.abspath(__file__))
art = os.path.join(here, '..', '..', 'mod-art')
import sys
sys.path.insert(0, here)
from cut_electric_cattail import cut   # v3.25: the teal card background cut away
im = cut(os.path.join(here, 'electric_cattail_original.webp'))
h = 80
im = im.resize((round(im.width * h / im.height), h), Image.LANCZOS)
im.save(os.path.join(art, 'electric_cattail.png'))

# Bubba's text, exactly as he wrote it (not translated)
text = ("电能猫尾草的尾巴同时兼任导弹发射器、针刺喷射器和毛线球遥控装置。当你在深夜听到屋顶传来规律的“哒哒”声，"
        "别担心，那只是她在用自己的尾巴练习摩尔斯电码，顺便把路过的僵尸扎成临时逗猫棒。")
font = ImageFont.truetype('/usr/share/fonts/truetype/wqy/wqy-zenhei.ttc', 13)
width, line_h = 252, 16
lines, cur = [], ''
for ch in text:
    if font.getlength(cur + ch) > width and cur:
        if ch in '，。、”':   # don't start a line with punctuation
            cur += ch
            lines.append(cur); cur = ''
            continue
        lines.append(cur); cur = ch
    else:
        cur += ch
if cur:
    lines.append(cur)
out = Image.new('RGBA', (width + 4, line_h * len(lines) + 2), (0, 0, 0, 0))
d = ImageDraw.Draw(out)
for i, line in enumerate(lines):
    d.text((0, i * line_h), line, font=font, fill=(40, 50, 90, 255))
out.save(os.path.join(art, 'electric_cattail_almanac.png'))
print(im.size, out.size, len(lines))
