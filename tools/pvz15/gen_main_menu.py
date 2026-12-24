#!/usr/bin/env python3
"""PvZ 1.5 (v5.29): draws the main menu and the More menu (src/Lawn/MainMenu.cpp) and packs them into MainMenuImages.h.

The menu is an HTML page (Bubba's approved design), rendered twice as big as the game's 800x600 screen:
  scene  the evening pond behind everything (JPEG)
  main   the main menu's buttons and cards, on a see-through sheet
  more   the More menu's cards
  bits   the moon, clouds, Bubba's Solar Pea and Lunar-shroom, fireflies, padlock, tag and the letters
MainMenu.cpp cuts each button out of its sheet, so the spots here (PILLS, CARDS...) must match the ones there.

Needs Pillow, numpy and node with playwright.  Usage (from the repo root):  python3 tools/pvz15/gen_main_menu.py
"""
import io, os, random, re, subprocess, tempfile
import numpy as np
from PIL import Image, ImageDraw, ImageFont, ImageFilter
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TMP = tempfile.mkdtemp()
FONT = os.path.join(ROOT, "tools/pvz15/fonts/PatrickHand-Regular.ttf")
random.seed(9)
for name in ("SkyCity", "GreatWall", "DinoMarsh", "Plantoween", "ZombieLab", "FoodFight", "Holiday", "Forest"):   # the worlds' pictures
    t = open(os.path.join(ROOT, "src/Lawn", name + "Image.h"), encoding="utf-8").read()
    t = t[t.index("[] = {") + 6:]
    open(os.path.join(TMP, name + ".jpg"), "wb").write(bytes(int(v) for v in re.findall(r"\d+", t[:t.index("}")])))
A = "file://" + ROOT + "/mod-art/"
W = "file://" + TMP + "/"
SOLAR = 'file://' + ROOT + '/tools/pvz15/gods_sprite/SOLAR'
def im(b,x,y,h,ex=''): return f'<img src="{b}.png" style="left:{x}px;top:{y}px;height:{h}px;{ex}">'
def ic(p,s=26): return f'<svg viewBox="0 0 32 32" width={s} height={s} fill="#fff3d6" stroke="#fff3d6" stroke-width="0" stroke-linejoin=round stroke-linecap=round>{p}</svg>'
L='fill="none" stroke-width="3"'
D='#24463f'
I=dict(
adv='<path d="M9 4 27 16 9 28Z" stroke-width="3"/>',
mini='<path d="M16 3l3.8 8.4 9.2 1-6.9 6.1 2 9L16 22.900l-8.100 4.600 2-9L3 12.400l9.200-1z" stroke-width="2"/>',
puz=f'<path d="M9 4h14v4l-2 2q7 4 7 10 0 8-7 9H11q-7-1-7-9 0-6 7-10L9 8z"/><path d="M12 17q0-4 4-4t4 3-4 5M16 25v.3" fill="none" stroke="{D}" stroke-width="2.6"/>',
surv='<path d="M7 3v26" stroke-width="3"/><path d="M8 5q6-3 10 0t9 0v13q-5 3-9 0t-10 0z"/>',
vs=f'<path d="M5 5l17 17M27 5 10 22M5 20l7 7M27 20l-7 7M8 24l-4 4M24 24l4 4" {L}/>',
more='<rect x="4" y="4" width="10" height="10" rx="3"/><rect x="18" y="4" width="10" height="10" rx="3"/><rect x="4" y="18" width="10" height="10" rx="3"/><rect x="18" y="18" width="10" height="10" rx="3"/>',
zen='<path d="M8 19h16l-3 10H11z"/><path d="M16 18v-7" stroke-width="2.500"/><path d="M16 12Q7 12 5 4q9 0 11 8zM16 10q1-7 11-7-1 8-11 9z"/>',
alm=f'<path d="M3 6q7-2 12 2v20q-5-4-12-2zM29 6q-7-2-12 2v20q5-4 12-2z"/>',
shop=f'<path d="M6 11h20l2 18H4z"/><path d="M11 14V8q0-5 5-5t5 5v6" {L} style="stroke:#fff3d6"/>',
ach=f'<path d="M9 3h14v8q0 8-7 9-7-1-7-9z"/><path d="M9 6H4q0 7 6 8M23 6h5q0 7-6 8" fill="none" stroke-width="2.500"/><path d="M14.500 19h3v5h5v5h-13v-5h5z"/>',
zom=f'<path d="M6 13q0-10 10-10t10 10v7q0 3-4 4v5H10v-5q-4-1-4-4z"/><circle cx="12" cy="14" r="3.400" fill="{D}"/><circle cx="21" cy="14" r="2.400" fill="{D}"/><path d="M12 22h8" stroke="{D}" stroke-width="2"/>',
opt=f'<circle cx="16" cy="16" r="7" fill="none" stroke-width="5"/>'+''.join(f'<path d="M16 4v3" stroke-width="5" transform="rotate({a} 16 16)"/>' for a in range(0,360,45)),
hlp='<path d="M10 11q0-6 6-6t6 6q0 4-6 7v2M16 27v.3" fill="none" stroke-width="4"/>',
qut='<path d="M8 8l16 16M24 8 8 24" fill="none" stroke-width="4.500"/>',
back='<path d="M20 5 9 16l11 11" fill="none" stroke-width="4.500"/>')
def blob(x,y,s,c,o): return f'<g transform="translate({x},{y}) scale({s})" fill="{c}" opacity="{o}"><ellipse rx="70" ry="13"/><ellipse cx="-14" cy="-10" rx="32" ry="16"/><ellipse cx="22" cy="-7" rx="26" ry="12"/></g>'
def tree(x,y,s,c): return f'<g transform="translate({x},{y}) scale({s})"><path d="M-5 0Q-2-30-3-55H4Q3-30 7 0z" fill="#4c4a55"/><g fill="{c}"><circle cx="0" cy="-75" r="34"/><circle cx="-28" cy="-58" r="24"/><circle cx="28" cy="-58" r="25"/></g></g>'
dots=[(random.randint(0,800), random.randint(0,170), random.choice([.7,1,1.4]), random.uniform(.3,.8)) for _ in range(45)]
stars=''.join(f'<circle cx="{x}" cy="{y}" r="{r}" fill="#fff" opacity="{o:.2f}"/>' for x, y, r, o in dots if x < 420 or y > 48)   # none behind the player's name, where they look like accents
grass=''.join(f'<path d="M{x} 600q{random.randint(-3,3)} -10 {random.randint(-6,6)} -{random.randint(12,24)}q4 9 6 24z" fill="#1f4a44"/>' for x in range(-4,806,8))
scene=f'''<svg width=800 height=600 style="left:0;top:0"><defs><linearGradient id=s x2=0 y2=1><stop stop-color="#35508a"/><stop offset=".35" stop-color="#8274ae"/><stop offset=".6" stop-color="#e9a59a"/><stop offset=".75" stop-color="#ffd9a3"/></linearGradient><linearGradient id=w x2=0 y2=1><stop stop-color="#f3bfa2"/><stop offset="1" stop-color="#6c86ab"/></linearGradient><linearGradient id=f x2=0 y2=1><stop stop-color="#4e8a68"/><stop offset="1" stop-color="#2b5b50"/></linearGradient></defs>
<rect width=800 height=600 fill="url(#s)"/>{stars}
<path d="M0 370Q110 300 230 350T470 330 660 340 800 300V600H0z" fill="#8f86ad"/><path d="M0 410Q140 350 300 400T600 385 800 370V600H0z" fill="#6a8a94"/>
<path d="M0 440Q400 410 800 440V530H0z" fill="url(#w)"/><g stroke="#fff3d9" stroke-width="2.500" stroke-linecap=round opacity=".5"><path d="M420 446h90M440 455h56M455 464h26M120 460h50M640 458h60"/></g>
{tree(20,470,1.500,'#3f7463')}{tree(790,468,1.600,'#38685e')}
<path d="M0 490Q200 455 420 490T800 478V600H0z" fill="url(#f)"/>{grass}</svg>'''
def pill(i,t,sub,x,y,w,h,on=0): return f'<div class="pill{" on" if on else ""}" style="left:{x}px;top:{y}px;width:{w}px;height:{h}px"><span class=ci>{ic(I[i],22)}</span><span>{t}</span>{f"<small>{sub}</small>" if sub else ""}</div>'
def rnd(i,t,x,y,s): return f'<div class=rn style="left:{x-s/2}px;top:{y}px;width:{s}px;height:{s}px">{ic(I[i],int(s*.5))}</div>'+(f'<div class=lb style="left:{x-60}px;top:{y+s+3}px">{t}</div>' if t else '')
def card(x,y,w,h,url,size,pos,t,sub,inner='',tag='',fs=30):
    return f'<div class=card style="left:{x}px;top:{y}px;width:{w}px;height:{h}px"><div class=pic style="background:url({url}) {pos}/{size}"></div>{inner}<div class=cap style="font-size:{fs}px">{t}{f"<small>{sub}</small>" if sub else ""}</div></div>'+(f'<div class=tag style="left:{x-6}px;top:{y+10}px">{tag}</div>' if tag else '')
P=lambda n:W+n+'.jpg'
top=rnd('opt','',684,12,36)+rnd('hlp','',728,12,36)+rnd('qut','',772,12,36)
main = top + f'<img src="{A}pvz15_title_logo.png" style="left:32px;top:6px;width:248px">'
main += ''.join(pill(a, t, '', 30, 140 + k * 60, 262, 52, k == 0) for k, (a, t) in enumerate(
    [('adv', 'Adventure'), ('mini', 'Mini-games'), ('puz', 'Puzzle'), ('surv', 'Survival'), ('more', 'More')]))
main += card(318,140,218,292,P('FoodFight'),'1180px','-330px -190px','Daily','A new level every day',im(A+'star_shroom',44,78,100))
main += card(554,140,218,292,P('GreatWall'),'760px','-300px -150px','Versus','Plants against zombies',im(SOLAR,18,48,150)+im(A+'vampire_0',112,58,140))
main += ''.join(rnd(a,b,200+k*100,466,70) for k,(a,b) in enumerate([('zen','Zen Garden'),('alm','Almanac'),('shop','Shop'),('ach','Achievements'),('zom','Zombatar')]))
M=[('Sandbox',P('SkyCity'),'620px','-20px -60px',im(A+'mega_bowling_bulb',33,22,88)),
    ('Challenges',P('GreatWall'),'620px','-190px -100px',im(A+'gladiantuar_helmet_1',38,22,90)),
    ('Custom Maps',P('DinoMarsh'),'420px','-120px -120px',im(A+'jicamagicker',38,24,88)),
    ('Boss Fights',P('Plantoween'),'600px','-160px -90px',im(A+'gladiantuar_body',26,18,134)),
    ('Zombie Lab',P('ZombieLab'),'520px','-330px -30px',im(A+'chrono_zombie',42,14,104)),
    ("Dave's Street",P('FoodFight'),'700px','-10px -20px',''),
    ('Holidays',P('Holiday'),'520px','-20px -14px',im(A+'ghost_pepper',50,20,92)),
    ('Auto',P('Forest'),'640px','-150px -90px',im(A+'gatling_turret',28,22,92))]
M.insert(2,('Extra Levels',P('Forest'),'640px','-250px -90px',im(A+'beeshooter',54,8,76)))
more = '<div class=ttl>More</div>'
for k,(t,u,s,p,i) in enumerate(M): more += card(94+k%3*208,84+k//3*138,196,128,u,s,p,t,'',i.replace('height:88px','height:72px').replace('height:90px','height:74px').replace('height:92px','height:74px').replace('height:104px','height:84px').replace('top:2','top:'),'',21)
more += pill('back', 'Back', '', 320, 512, 160, 44)
def page(body, extra=''): return f'''<meta charset=utf8><style>@font-face{{font-family:B;src:url(file://{FONT})}}
body{{margin:0;width:800px;height:600px;overflow:hidden;position:relative;font-family:B;color:#fff3d6}}svg,img,div{{position:absolute;box-sizing:border-box}}.pill svg,.rn svg{{position:static}}
.pill{{background:#24463fe0;border-radius:26px;display:flex;align-items:center;gap:12px;padding:0 16px 0 5px;font-size:25px;box-shadow:0 3px 0 #0003}}.pill.on{{background:#5c9a56}}.pill small{{margin-left:auto;font-size:20px;color:#ffe7a0}}
.ci{{width:34px;height:34px;border-radius:50%;background:#ffffff22;display:flex;align-items:center;justify-content:center}}
.rn{{background:#24463fe8;border:3px solid #fff3d6cc;border-radius:50%;display:flex;align-items:center;justify-content:center;box-shadow:0 3px 0 #0003}}
.lb{{width:120px;text-align:center;font-size:18px;text-shadow:0 1px 3px #0009}}
.card{{border-radius:20px;overflow:hidden;border:4px solid #fff3d6;box-shadow:0 5px 0 #0003;background:#24463f}}.pic{{inset:0}}.pic:after{{content:"";position:absolute;inset:0;background:linear-gradient(#ffd9a322,#24463f55)}}
.cap{{left:0;right:0;bottom:0;padding:4px 6px 6px;text-align:center;background:#24463fee;line-height:1.050}}.cap small{{display:block;font-size:15px;color:#cfe3c4;margin-top:3px}}
.tag{{background:#e9876f;border-radius:4px 14px 14px 4px;padding:3px 13px 4px 11px;font-size:18px;box-shadow:0 2px 0 #0003}}
.who{{right:142px;top:17px;font-size:21px;white-space:nowrap;text-shadow:0 1px 3px #0008}}b{{font-weight:400;color:#ffe7a0}}.ver{{left:0;right:0;bottom:7px;text-align:center;font-size:15px;opacity:.8}}
.ttl{{left:0;right:0;top:18px;text-align:center;font-size:44px;text-shadow:0 2px 4px #0006}}.z{{text-shadow:0 1px 2px #0007}}{extra}</style><body>{body}'''

def render(name, body, extra=''):
    path = os.path.join(TMP, name)
    open(path + '.html', 'w').write(page(body, extra))
    js = ("const{chromium}=require('playwright');(async()=>{const b=await chromium.launch();const p=await b.newPage({viewport:{width:800,"
          "height:600},deviceScaleFactor:2});await p.goto('file://%s.html');await p.waitForTimeout(400);"
          "await p.screenshot({path:'%s.png',omitBackground:true});await b.close()})()" % (path, path))
    subprocess.run(['node', '-e', js], check=True)
    return Image.open(path + '.png').convert('RGBA')


def bleed(im):
    """see-through pixels get the color of the ones beside them, so scaling the picture makes no dark edges"""
    a = np.asarray(im).copy()
    small = im.convert('RGBa').filter(ImageFilter.BoxBlur(3)).convert('RGBA')
    clear = a[..., 3] == 0
    a[clear, :3] = np.asarray(small)[clear, :3]
    return Image.fromarray(a)


# ---- the bits sheet: name -> spot, in sheet pixels (2 a screen pixel) ----
MX = 80
moon = f'''<svg width=800 height=600 style="left:0;top:0"><circle cx={MX} cy=66 r=70 fill="#fff3cf" opacity=".12"/><circle cx={MX} cy=66 r=46 fill="#fff3cf" opacity=".18"/><circle cx={MX} cy=66 r=32 fill="#fff3d9"/><g fill="#e9d6b4"><circle cx={MX-10} cy=58 r=6 /><circle cx={MX+10} cy=74 r=8 /><circle cx={MX+12} cy=52 r=3.500 /></g>
{''.join(blob(90, 180 + i * 50, 1, c, o) for i, (c, o) in enumerate([('#ffd9d0', .45), ('#ffe2c4', .42)]))}
<circle cx=230 cy=30 r=8 fill="#ffe98a" opacity=".22"/><circle cx=230 cy=30 r=2 fill="#fff6b8"/>
<g transform="translate(262,18)"><path d="M5 11V8q0-6 6-6t6 6v3" fill="none" stroke="#fff3d6" stroke-width="3"/><rect x="2" y="10" width="18" height="14" rx="4" fill="#fff3d6"/><circle cx="11" cy="17" r="2.6" fill="#24463f"/></g></svg>'''
moon += '<div class=tag style="left:200px;top:60px">New today</div>'
moon += im(SOLAR, 330, 10, 102) + im(SOLAR.replace('SOLAR', 'SLEEP'), 420, 10, 82)
bits = render('bits', moon)
f = ImageFont.truetype(FONT, 50)
d = ImageDraw.Draw(bits)
glyphs, x, y = [], 4, 620
for c in range(32, 127):
    w = f.getlength(chr(c))
    if x + w + 12 > 1590:
        x, y = 4, y + 72
    d.text((x + 4, y), chr(c), font=f, fill=(255, 255, 255, 255))
    glyphs.append((x, y, int(w) + 9, w / 2))
    x += int(w) + 13
bits = bits.crop((0, 0, 1600, y + 72))


def pack(im, jpg=False):
    out = io.BytesIO()
    if jpg:
        im.convert('RGB').save(out, 'JPEG', quality=92, subsampling=0)
    else:
        bleed(im).save(out, 'PNG', optimize=True)
    return out.getvalue()


files = [('Scene', pack(render('scene', scene), True)), ('Main', pack(render('main', main))),
         ('More', pack(render('more', more, '.card img{margin-left:20px}'))), ('Bits', pack(bits))]
with open(os.path.join(ROOT, 'src/Lawn/MainMenuImages.h'), 'w', newline='\n') as h:
    h.write('// PvZ 1.5 (v5.29): the main menu pictures. Made by tools/pvz15/gen_main_menu.py\n#pragma once\n#include <cstddef>\n')
    h.write('struct MenuGlyph { short mX, mY, mWidth; float mAdvance; };   // letters 32..126 on the bits sheet, 72 sheet pixels tall, drawn at size 25\n')
    h.write('static const MenuGlyph kMenuGlyphs[] = {\n' + ''.join('{%d,%d,%d,%.2ff},' % g + ('\n' if i % 8 == 7 else '') for i, g in enumerate(glyphs)) + '};\n')
    for n, data in files:
        print(n, len(data) // 1024, 'KB')
        h.write('static const unsigned char kMenu%s[] = {\n' % n)
        for i in range(0, len(data), 24):
            h.write(','.join(map(str, data[i:i + 24])) + ',\n')
        h.write('};\n')
if os.environ.get('MENU_KEEP'):
    print(TMP); bits.save(TMP + '/sheet.png')
