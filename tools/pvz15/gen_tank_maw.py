"""v5.25: the Tank Maw from Bubba's own drawing, tools/pvz15/tank_maw_original.png: the Titan Chomper Maw in green, with the
Gatling Pea Turret's barrels in his mouth. It is small (250 wide, white background) and a bit cut off on two sides, but it
lines up with the Maw's drawing, so it is laid over that one: whatever is missing or hidden behind the barrels comes from
the Maw, painted in the colors the same spots have in the Tank Maw. Same canvas and hinge as the Maw's pictures:
  tank_maw_body / _jaw / _lip       his mouth without the barrels, for biting and chewing
  tank_maw_idle / _gun / _idle_lip  with the barrels, for shooting (the same jaw in between)
tank_maw.png is all of him, for the packet.
Run: python tools/pvz15/gen_tank_maw.py, then gen_modart.py (needs opencv-python and scipy)"""
import os
import cv2
import numpy as np
from PIL import Image
from scipy.spatial import cKDTree
import gen_titan_chomper as maw   # the outlines of his jaw, tusk and lip (this makes the Maw's pictures again too)

HERE = os.path.dirname(os.path.abspath(__file__))
SCALE, LEFT, TOP = 1.1155, -76.4, -31.6   # the Maw's drawing to this one at 1000 wide (measured with findTransformECC)
GUN = [(285, 370), (370, 235), (370, 200), (430, 180), (520, 165), (590, 215), (620, 290), (655, 295), (710, 340), (725, 420), (745, 480), (735, 560),
       (780, 600), (800, 680), (780, 760), (760, 820), (770, 850), (590, 925), (500, 945), (430, 935), (340, 905), (335, 865), (235, 695), (245, 640), (265, 560), (270, 420)]
GUN = [(560 + x / 3, 270 + y / 3) for x, y in GUN]
MOUTH = [(640, 330), (700, 300), (760, 330), (897, 300), (897, 540), (820, 560), (660, 590), (620, 480)]   # where the Maw has a tongue and he doesn't

old = np.array(Image.open(os.path.join(HERE, "titan_chomper_original.webp")).convert("RGBA"))
size = (old.shape[1], old.shape[0])
new = np.array(Image.open(os.path.join(HERE, "tank_maw_original.png")).convert("RGB").resize((1000, 804), Image.LANCZOS))
place = np.array([[SCALE, 0, LEFT], [0, SCALE, TOP]])
seen = cv2.warpAffine(np.full(new.shape[:2], 255, np.uint8), place, size, flags=cv2.INTER_LINEAR | cv2.WARP_INVERSE_MAP) == 255
new = cv2.warpAffine(new, place, size, flags=cv2.INTER_LINEAR | cv2.WARP_INVERSE_MAP, borderValue=(255, 255, 255))

gun, mouth = maw.mask(GUN, size) > 0, maw.mask(MOUTH, size) > 0
near_gun = cv2.dilate(gun.astype(np.uint8), np.ones((9, 9), np.uint8)) > 0
white = new.min(axis=2) > 225
near_white = cv2.dilate((white & ~gun).astype(np.uint8), np.ones((9, 9), np.uint8)) > 0
solid = cv2.erode((old[..., 3] == 255).astype(np.uint8), np.ones((5, 5), np.uint8)) > 0

# the Maw in the Tank Maw's colors
known = seen & solid & ~near_gun & ~near_white & ~mouth
rng = np.random.default_rng(1)
pick = rng.choice(np.flatnonzero(known), 60000, replace=False)
tree = cKDTree(old[..., :3].reshape(-1, 3)[pick].astype(np.float32))
_, at = tree.query(old[..., :3].reshape(-1, 3).astype(np.float32), k=24)
paint = np.median(new.reshape(-1, 3)[pick][at], axis=1).reshape(old.shape[0], old.shape[1], 3).astype(np.uint8)

whole = np.dstack([np.where((known & (old[..., 3] > 0))[..., None], new, paint), old[..., 3]])
idle = whole.copy()
bare = mouth & ~gun   # around the barrels exactly as he is drawn: no tongue, and what is white there is see-through
clear = 1 - np.clip((new.min(axis=2).astype(np.float32) - 60) / 180, 0, 1)
idle[bare, :3] = np.clip((new[bare].astype(np.float32) - 255 * (1 - clear[bare, None])) / np.maximum(clear[bare, None], 0.05), 0, 255)
idle[bare, 3] = (np.minimum(clear, old[..., 3] / 255.0)[bare] * 255).astype(np.uint8)
light = bare & (new.min(axis=2) <= 200)   # teeth are light too, but not white
idle[light, :3], idle[light, 3] = new[light], old[..., 3][light]
idle[gun, :3], idle[gun, 3] = new[gun], 255


throat = maw.mask([(330, 330), (420, 250), (600, 300), (640, 380), (640, 470), (400, 430), (360, 390)], size) > 0


def parts(rgba, throat_color, shade_color, edge_color):
    """the body without the jaw, the jaw, and the lip, like gen_titan_chomper.py cuts them"""
    rgb, alpha = rgba[..., :3].copy(), rgba[..., 3]
    jaw, tusk, lip = (maw.mask(p, size) for p in (maw.JAW, maw.TUSK, maw.LIP))
    jaw_im = np.dstack([maw.fill(rgb, cv2.dilate(tusk, np.ones((9, 9), np.uint8))), np.where(jaw > 0, alpha, 0).astype(np.uint8)])
    gone = ((jaw > 0) | (maw.bump > 0)) & (tusk == 0)
    body = rgba.copy()
    body[gone & ~throat, 3] = 0
    body[gone & throat] = throat_color + (255,)
    body[gone & (maw.shade > 0)] = shade_color + (255,)
    body[gone & (maw.edge > 0)] = edge_color + (255,)
    return body, jaw_im, np.dstack([rgb, np.where(lip > 0, alpha, 0).astype(np.uint8)])


colors = (6, 52, 10), (10, 92, 14), (4, 34, 8)
body, jaw_im, lip_im = parts(whole, *colors)
body[:350, 690:, 3] = 0                    # leftover bits of the outline of his upper teeth
behind = idle.copy()                       # the idle body, with the barrels taken out again: they are drawn over the jaw
behind[gun] = whole[gun]
_, _, idle_lip = parts(behind, *colors)      # (the jaw stays in this body: it only moves a tiny bit there, and that way no gap shows)
idle_lip[gun, 3] = 0
soft = cv2.GaussianBlur(gun.astype(np.float32), (0, 0), 1.2)
gun_im = np.dstack([new, (soft * 255).astype(np.uint8)])

layers = {"tank_maw": idle, "tank_maw_body": body, "tank_maw_jaw": jaw_im, "tank_maw_lip": lip_im,
          "tank_maw_idle": behind, "tank_maw_gun": gun_im, "tank_maw_idle_lip": idle_lip}
for name, arr in layers.items():
    maw.small(arr, name)

if os.environ.get("PREVIEW"):   # shooting, biting, chewing, whole
    sheet = Image.new("RGB", (size[0] * 2, size[1] * 2), (150, 110, 190))
    pic = {k: Image.fromarray(v, "RGBA") for k, v in layers.items()}
    for i, (names, deg) in enumerate(((("idle", "jaw", "gun", "idle_lip"), 1.5), (("body", "jaw", "lip"), -9), (("body", "jaw", "lip"), 24), (("",), 0))):
        f = Image.new("RGBA", size)
        for n in names:
            p = pic["tank_maw_" + n if n else "tank_maw"]
            f.alpha_composite(p.rotate(-deg, Image.BICUBIC, center=maw.HINGE) if n == "jaw" else p)
        sheet.paste(f, (i % 2 * size[0], i // 2 * size[1]), f)
    sheet.save(os.environ["PREVIEW"])
