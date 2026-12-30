"""Le personnage des gabarits : une poupée d'atelier dessinée ici, sa texture et ses expressions."""
import math

import numpy as np
from PIL import Image, ImageDraw, ImageFont

from rendu import matrix

CREAM, TEAL, DARK, CORAL, SUN = (246, 236, 214), (46, 158, 160), (38, 46, 60), (240, 120, 98), (250, 200, 84)
SIZE = 256
# zones de la texture : x, y, largeur, hauteur
HEAD, BODY, LIMB, BALL = (0, 0, 160, 128), (0, 128, 160, 128), (160, 0, 96, 128), (160, 128, 96, 128)

# os : nom, parent, position dans le modèle. Les six premiers et les deux derniers sont ceux que le jeu demande.
BONES = [
    ("y000000_output", None, (0, 0, 0)), ("skin1", "y000000_output", (0, 0, 0)), ("col01", "y000000_output", (0, 0, 0)),
    ("c_gbl", "y000000_output", (0, 0, 0)), ("c_c1", "c_gbl", (0, 2.0, 0)), ("c_head", "c_c1", (0, 4.5, 0)),
    ("c_hir1", "c_head", (0, 7.9, 0)),
    ("l_a2", "c_c1", (1.35, 3.9, 0)), ("l_a3", "l_a2", (2.35, 3.1, 0.1)),
    ("r_a2", "c_c1", (-1.35, 3.9, 0)), ("r_a3", "r_a2", (-2.35, 3.1, 0.1)),
    ("l_l1", "c_gbl", (0.8, 1.6, 0)), ("r_l1", "c_gbl", (-0.8, 1.6, 0)),
    ("emofx01", "c_head", (0, 8.6, 0)), ("pintage01", "c_head", (1.6, 6.2, 1.2)),
]
MOVING = [b[0] for b in BONES if b[0][:2] in ("c_", "l_", "r_")]  # ceux que les animations déplacent
SKIN = MOVING
HEIGHT = 9.4


# --- texture ------------------------------------------------------------------------------------------------------
def _font(size):
    return ImageFont.load_default(size)


def _zone(d, box, color, label, step=16):
    """Fond uni, quadrillage discret et nom de la zone : on voit où va chaque morceau de l'image."""
    x, y, w, h = box
    d.rectangle((x, y, x + w - 1, y + h - 1), fill=color)
    line = tuple(int(c * 0.93) for c in color)
    for i in range(0, w, step):
        d.line((x + i, y, x + i, y + h - 1), fill=line)
    for i in range(0, h, step):
        d.line((x, y + i, x + w - 1, y + i), fill=line)
    d.text((x + 4, y + h - 13), label, fill=tuple(int(c * 0.72) for c in color), font=_font(10))


def texture(face="normal"):
    k = 4  # dessinée en grand, puis réduite
    im = Image.new("RGB", (SIZE, SIZE), CREAM)
    d = ImageDraw.Draw(im)
    _zone(d, HEAD, CREAM, "TETE")
    _zone(d, BODY, TEAL, "CORPS")
    _zone(d, LIMB, TEAL, "BRAS, JAMBES")
    _zone(d, BALL, SUN, "ANTENNE")
    im = im.resize((SIZE * k, SIZE * k), Image.LANCZOS)
    d = ImageDraw.Draw(im)

    def oval(x, y, rx, ry, color):
        d.ellipse(((x - rx) * k, (y - ry) * k, (x + rx) * k, (y + ry) * k), fill=color)

    def arc(x, y, rx, ry, a, b, w=2.4, color=DARK):
        d.arc(((x - rx) * k, (y - ry) * k, (x + rx) * k, (y + ry) * k), a, b, fill=color, width=int(w * k))

    def line(*p, w=2.4):
        d.line([(x * k, y * k) for x, y in p], fill=DARK, width=int(w * k), joint="curve")

    cx, cy = 80, 66  # le milieu du visage
    for s in (-1, 1):
        x = cx + 13 * s
        oval(cx + 21 * s, cy + 11, 4.6, 3.4, CORAL)
        if face == "content":
            arc(x, cy + 2, 5, 6, 180, 360, 2.8)
        elif face == "etonne":
            oval(x, cy, 6, 8, DARK)
            oval(x, cy, 4.2, 6, (255, 255, 255))
            oval(x, cy, 2, 2.8, DARK)
        else:
            oval(x, cy, 4.6, 7, DARK)
            oval(x - 1.4, cy - 2.6, 1.5, 2.2, (255, 255, 255))
        if face == "fache":
            line((x + 7 * s, cy - 12), (x - 5 * s, cy - 6), w=3)
    if face == "content":
        d.chord(((cx - 7) * k, (cy + 4) * k, (cx + 7) * k, (cy + 20) * k), 0, 180, fill=(160, 52, 60))
        arc(cx, cy + 12, 7, 8, 0, 180)
        line((cx - 7, cy + 12), (cx + 7, cy + 12))
    elif face == "etonne":
        oval(cx, cy + 16, 3.6, 5, (160, 52, 60))
    elif face == "fache":
        arc(cx, cy + 18, 6, 5, 180, 360)
    else:
        arc(cx, cy + 9, 6, 5, 20, 160)
    # emblème du corps : une équerre dans un rond
    x, y = 80, 188
    oval(x, y, 15, 17, CREAM)
    d.polygon([(px * k, py * k) for px, py in ((x - 8, y + 9), (x + 9, y + 9), (x - 8, y - 10))], fill=CORAL)
    d.polygon([(px * k, py * k) for px, py in ((x - 4, y + 5), (x + 1, y + 5), (x - 4, y - 1))], fill=CREAM)
    # mains et pieds : le bas de la zone des membres
    d.rectangle((160 * k, 72 * k, 256 * k, 114 * k), fill=CREAM)
    return im.resize((SIZE, SIZE), Image.LANCZOS)


# --- maillage -----------------------------------------------------------------------------------------------------
class Model:
    def __init__(self):
        self.v, self.f = [], []

    def blob(self, center, radii, zone, weights, rings=10, sides=16, lean=(0, 0)):
        """Une boule étirée. Son image est enroulée autour, le milieu devant (+z)."""
        first, (zx, zy, zw, zh) = len(self.v), zone
        center, radii = np.array(center, float), np.array(radii, float)
        for i in range(rings + 1):
            t = math.pi * i / rings
            for j in range(sides + 1):
                a = 2 * math.pi * j / sides - math.pi
                n = np.array((math.sin(t) * math.sin(a), math.cos(t), math.sin(t) * math.cos(a)))
                p = center + n * radii + np.array((lean[0], 0, lean[1])) * math.cos(t)
                normal = n / radii
                normal /= np.linalg.norm(normal)
                uv = ((zx + 1 + (zw - 2) * j / sides) / SIZE, (zy + 1 + (zh - 2) * i / rings) / SIZE)
                self.v.append((p, normal, uv, weights(p)))
        for i in range(rings):
            for j in range(sides):
                a, b = first + i * (sides + 1) + j, first + (i + 1) * (sides + 1) + j
                if i:
                    self.f.append((a, b, a + 1))
                if i < rings - 1:
                    self.f.append((a + 1, b, b + 1))

    def arrays(self):
        """Les sommets du modèle, puis les mêmes retournés, marqués 1 : le jeu les gonfle pour tracer le contour."""
        rows, faces = [], list(self.f)
        for hull in (0, 1):
            for p, n, uv, w in self.v:
                w = sorted(((x, SKIN.index(b)) for b, x in w.items() if x > 0.01), reverse=True)[:4]
                total = sum(x for x, _ in w)
                w += [(0, 0)] * (4 - len(w))
                rows.append([*p, *n, *uv, *(x / total for x, _ in w), *(float(i) for _, i in w), float(hull), 0, 0, 0])
        faces += [(a + len(self.v), c + len(self.v), b + len(self.v)) for a, b, c in self.f]
        return np.array(rows, "<f4"), faces


def model():
    m = Model()

    def blend(low, high, y0, y1, axis=1):
        def w(p):
            t = min(1, max(0, (p[axis] - y0) / (y1 - y0)))
            return {low: 1 - t, high: t}
        return w

    m.blob((0, 6.0, 0), (2.15, 1.95, 1.9), HEAD, lambda p: {"c_head": 1}, 12, 18)
    m.blob((0, 3.0, 0), (1.45, 1.75, 1.25), BODY, blend("c_c1", "c_head", 4.0, 5.2), 9, 14)
    m.blob((0, 8.15, 0), (0.16, 0.6, 0.16), BALL, blend("c_head", "c_hir1", 7.8, 8.3), 4, 6)
    m.blob((0, 8.85, 0), (0.45, 0.45, 0.45), BALL, lambda p: {"c_hir1": 1}, 6, 10)
    for s, side in ((1, "l"), (-1, "r")):
        arm, hand, leg = side + "_a2", side + "_a3", side + "_l1"

        def bend(p, a=arm, h=hand, s=s):
            t = min(1, max(0, (s * p[0] - 1.9) / 0.7))
            return {a: 1 - t, h: t}

        m.blob((s * 1.9, 3.05, 0.05), (0.42, 1.05, 0.42), LIMB, bend, 7, 8, (-s * 0.62, 0))
        m.blob((s * 0.8, 1.15, 0), (0.5, 0.95, 0.5), LIMB, lambda p, b=leg: {b: 1}, 5, 8)
        m.blob((s * 0.85, 0.42, 0.28), (0.66, 0.42, 0.95), (160, 72, 96, 42), lambda p, b=leg: {b: 1}, 6, 10)
    return m


def collision():
    """La boîte où l'on peut toucher le personnage, au sol à partir de y = 0,5."""
    x, z = 2.2, 2.0
    v = [(a * x, y, c * z) for c in (-1, 1) for y in (0.5, 8.0) for a in (-1, 1)]
    quads = ((1, 0, 2, 3), (4, 5, 7, 6), (0, 1, 5, 4), (3, 2, 6, 7), (0, 4, 6, 2), (5, 1, 3, 7))
    return np.array(v, "<f4"), [t for a, b, c, d in quads for t in ((a, b, c), (a, c, d))]


# --- mouvements ---------------------------------------------------------------------------------------------------
def quat(x, y, z):
    """Angles en degrés, appliqués dans l'ordre x, y, z -> quaternion."""
    q = np.array((0, 0, 0, 1.0))
    for axis, a in enumerate((x, y, z)):
        h = math.radians(a) / 2
        r = np.zeros(4)
        r[axis], r[3] = math.sin(h), math.cos(h)
        (ax, ay, az, aw), (bx, by, bz, bw) = r, q
        q = np.array((aw * bx + ax * bw + ay * bz - az * by, aw * by - ax * bz + ay * bw + az * bx, aw * bz + ax * by - ay * bx + az * bw,
                      aw * bw - ax * bx - ay * by - az * bz))
    return q


def wave(t, n=1, shift=0.0):
    return math.sin(2 * math.pi * (n * t + shift))


def bump(t, a, b):
    """0 avant a, 1 au milieu, 0 après b."""
    return math.sin(math.pi * (t - a) / (b - a)) ** 2 if a < t < b else 0.0


def ease(t, a=0.0, b=1.0):
    t = min(1, max(0, (t - a) / (b - a)))
    return t * t * (3 - 2 * t)


# Une pose : {os: (rotation x y z, déplacement x y z, taille)}. t va de 0 à 1 dans le mouvement.
def pose(rot=None, move=None, size=None):
    return rot or {}, move or {}, size or {}


def breathe(t, n=1, k=1.0):
    s = wave(t, n) * k
    return pose({"c_head": (2 * s, 0, 0), "l_a2": (0, 0, -4 * s), "r_a2": (0, 0, 4 * s), "c_hir1": (0, 0, 6 * wave(t, n, 0.2) * k)},
                {"c_c1": (0, 0.06 * s, 0)}, {"c_c1": (1 - 0.01 * s, 1 + 0.02 * s, 1 - 0.01 * s)})


def rest(t):
    return pose()


def stand(t):
    return breathe(t)


def idle(t):
    r, m, s = breathe(t, 2)
    r["c_head"] = (0, 28 * wave(t), 12 * bump(t, 0.1, 0.5) - 12 * bump(t, 0.5, 0.9))
    r["c_hir1"] = (0, 0, -20 * wave(t, 1, -0.05))
    return r, m, s


def talk(t):
    r, m, s = breathe(t, 2)
    r["c_head"] = (7 * wave(t, 2), 6 * wave(t), 0)
    r["l_a2"], r["r_a2"] = (-25, 0, 18 + 14 * wave(t, 2)), (-25, 0, -18 + 14 * wave(t, 2, 0.5))
    return r, m, s


def walk(t, swing=32, lift=0.18, lean=4):
    a = wave(t)
    return pose({"l_l1": (-swing * a, 0, 0), "r_l1": (swing * a, 0, 0), "l_a2": (swing * a, 0, 6), "r_a2": (-swing * a, 0, -6),
                 "c_c1": (lean, 5 * a, 3 * a), "c_head": (-lean, -5 * a, 0), "c_hir1": (-12 * abs(a), 0, 0)},
                {"c_gbl": (0, lift * abs(wave(t, 1, 0.25)) - lift, 0)})


def run(t):
    r, m, s = walk(t, 52, 0.45, 14)
    r["l_a2"], r["r_a2"] = (r["l_a2"][0] - 20, 0, 22), (r["r_a2"][0] - 20, 0, -22)
    m["c_gbl"] = (0, 0.45 * abs(wave(t, 1, 0.25)), 0)
    return r, m, s


def guard_stance(t, k=1.0):
    r, m, s = breathe(t, 1, 1.4)
    r["l_a2"], r["r_a2"] = (-55 * k, 0, 24), (-55 * k, 0, -24)
    r["c_c1"], r["l_l1"], r["r_l1"] = (8 * k, 0, 0), (0, 0, 8), (0, 0, -8)
    return r, m, s


def tired(t):
    s = wave(t, 2)
    return pose({"c_c1": (24 + 4 * s, 0, 0), "c_head": (16 + 6 * s, 0, 0), "l_a2": (-24, 0, -10), "r_a2": (-24, 0, 10), "c_hir1": (30, 0, 10 * s)},
                {"c_c1": (0, -0.25 + 0.08 * s, 0)})


def lazy(t):
    r, m, s = breathe(t)
    r.update({"c_c1": (-8, 0, 6), "c_head": (-12, 0, 10 + 5 * wave(t)), "l_a2": (-150, 0, -30), "r_a2": (-150, 0, 30)})
    return r, m, s


def joy(t):
    j = abs(wave(t, 1))
    return pose({"l_a2": (0, 0, 72 + 10 * wave(t, 2)), "r_a2": (0, 0, -72 - 10 * wave(t, 2)), "c_head": (-8 * j, 0, 8 * wave(t)),
                 "l_l1": (0, 0, 12 * j), "r_l1": (0, 0, -12 * j)}, {"c_gbl": (0, 1.1 * j, 0)})


def attack(t, hit=0.4):
    back, forward = bump(t, 0.0, hit), bump(t, hit * 0.6, min(1, hit + 0.35))
    r, m, s = guard_stance(t, 1 - ease(t, 0, 0.15) + ease(t, 0.8, 1))
    r["c_c1"] = (r["c_c1"][0] - 14 * back + 26 * forward, 38 * back - 46 * forward, 0)
    r["r_a2"] = (r["r_a2"][0] + 70 * back - 60 * forward, 0, -24 - 20 * back)
    r["r_a3"] = (-20 * forward, 0, 0)
    m["c_gbl"] = (0, 0.35 * forward, 1.7 * forward - 0.5 * back)
    return r, m, s


def cast(t, hit=0.44):
    up, push = bump(t, 0.0, hit + 0.1), bump(t, hit - 0.12, 1.0)
    r, m, s = guard_stance(t)
    r["l_a2"], r["r_a2"] = (-55 - 60 * up - 30 * push, 0, 24 + 50 * up), (-55 - 60 * up - 30 * push, 0, -24 - 50 * up)
    r["c_c1"] = (8 - 16 * up + 14 * push, 0, 0)
    m["c_gbl"] = (0, 0.6 * up, 0.4 * push)
    s["c_hir1"] = (1 + 0.7 * up,) * 3
    return r, m, s


def block(t):
    s = wave(t)
    return pose({"l_a2": (-95, 0, -34), "r_a2": (-95, 0, 34), "l_a3": (0, 0, -20), "r_a3": (0, 0, 20), "c_c1": (14, 0, 0), "c_head": (12 + s, 0, 0)},
                {"c_c1": (0, -0.35 + 0.03 * s, 0)})


def dodge(t):
    k = bump(t, 0, 1)
    return pose({"c_c1": (0, 0, -24 * k), "c_head": (0, 0, 14 * k)}, {"c_gbl": (1.3 * k, 0.5 * k, 0)})


def hurt(t):
    k = bump(t, -0.3, 1)
    return pose({"c_c1": (-26 * k, 0, 0), "c_head": (-18 * k, 0, 8 * k), "l_a2": (20 * k, 0, 50 * k), "r_a2": (20 * k, 0, -50 * k)}, {"c_gbl": (0, 0.2 * k, -0.7 * k)})


def fall(t):
    k = ease(t, 0.15, 0.7)
    b = 0.35 * bump(t, 0.7, 0.95)
    return pose({"c_gbl": (-86 * k, 0, 0), "l_a2": (0, 0, 70 * k), "r_a2": (0, 0, -70 * k), "c_head": (-10 * bump(t, 0, 0.6), 0, 14 * k)},
                {"c_gbl": (0, 1.35 * k + b, 0)})


def down(t):
    return fall(1.0)


def charge(t):
    s = wave(t, 4) * 0.5
    return pose({"l_a2": (-70, 0, 40), "r_a2": (-70, 0, -40), "c_c1": (12, 0, s), "c_head": (4, 0, -s), "c_hir1": (0, 0, 14 * wave(t, 3))},
                {"c_c1": (0.03 * s, -0.25, 0)}, {"c_hir1": (1.3 + 0.2 * wave(t, 2),) * 3})


def special(t):
    up, spin = ease(t, 0.05, 0.35), ease(t, 0.35, 0.8)
    return pose({"c_gbl": (0, 360 * spin, 0), "l_a2": (-30 * up, 0, 78 * up), "r_a2": (-30 * up, 0, -78 * up), "c_head": (-12 * up, 0, 0)},
                {"c_gbl": (0, 1.8 * up + 0.12 * wave(t, 3) * up, 0)}, {"c_hir1": (1 + 1.1 * up,) * 3})


def special_end(t):
    k = 1 - ease(t)
    return pose({"l_a2": (-30 * k - 60 * bump(t, 0, 1), 0, 78 * k), "r_a2": (-30 * k - 60 * bump(t, 0, 1), 0, -78 * k), "c_c1": (24 * bump(t, 0, 1), 0, 0)},
                {"c_gbl": (0, 1.8 * k, 1.2 * bump(t, 0, 1))}, {"c_hir1": (1 + 1.1 * k,) * 3})


def cheer(kind, loop):
    """Quatre poses de victoire : on y arrive, puis on y reste."""
    target = [
        ({"l_a2": (0, 0, 80), "r_a2": (0, 0, -80)}, 0.5), ({"r_a2": (0, 0, -84), "l_a2": (-20, 0, -12), "c_head": (0, 0, -10)}, 0.2),
        ({"l_a2": (-60, 0, -40), "r_a2": (-60, 0, 40), "c_head": (12, 0, 0)}, 0.0), ({"l_a2": (0, 0, 60), "r_a2": (0, 0, -60), "c_c1": (-8, 0, 0)}, 0.35)][kind]

    def f(t):
        k = 1.0 if loop else ease(t, 0.1, 0.8)
        r = {b: tuple(a * k for a in v) for b, v in target[0].items()}
        j = target[1] * abs(wave(t, 1)) if loop else target[1] * 2.4 * bump(t, 0.2, 0.9)
        h = r.get("c_head", (0, 0, 0))
        r["c_head"] = (h[0], h[1], h[2] + (6 * wave(t) if loop else 0))
        return pose(r, {"c_gbl": (0, j, 0)})
    return f


def slide(t):
    return pose({"l_a2": (-150, 0, -10), "r_a2": (-150, 0, 10), "l_l1": (-40, 0, 8), "r_l1": (-40, 0, -8), "c_head": (6 * wave(t), 0, 0)})


STEP, HIT, BEGIN, END = 1200, 1300, 1211, 1210  # événements : un pas, le coup porte, début et fin de la zone touchée
STEPS = [(0.25, STEP), (0.75, STEP)]


def strike(at):
    return [(at - 0.08, BEGIN), (at, HIT), (at + 0.08, END)]


# archive -> [(nom que le jeu demande, images, pose, événements)]
CLIPS = {
    "p10": [("t", 1, rest, []), ("立ち1L", 90, stand, []), ("立ち1アイドリング1", 90, idle, []), ("立ち1会話1L", 60, talk, []), ("歩き1L", 28, walk, STEPS),
            ("走り1L", 18, run, STEPS), ("ふしぎなレンズ1L", 30, lazy, [])],
    "p20": [("戦1立ち1", 30, guard_stance, []), ("戦1立ち1L", 80, guard_stance, []), ("戦1立ち1アイドリング1", 60, idle, []), ("戦1疲れ1L", 70, tired, []),
            ("戦1さぼり1L", 80, lazy, []), ("戦1喜び1", 36, joy, []), ("戦1こうげき1", 40, attack, [(0.4, HIT)]), ("戦1ようじゅつ1", 45, cast, [(0.4444, HIT)]),
            ("戦1ガード1L", 40, block, []), ("戦1回避1", 16, dodge, []), ("戦1ダメージ1", 20, hurt, []), ("戦1死1", 48, fall, []), ("戦1死1L", 2, down, []),
            ("戦1ため1L", 60, charge, []), ("戦1ひっさつ1", 90, special, []), ("戦1ひっさつ1終", 25, special_end, [(0.02, HIT)])],
    "p21": [(f"戦1勝利{i + 1}{'L' if loop else ''}", 50 if loop else 40, cheer(i, loop), []) for i in range(4) for loop in (False, True)],
    "p80": [("立ち1L", 90, stand, []), ("立ち1アイドリング1", 90, idle, []), ("立ち1会話1L", 60, talk, []), ("歩き1L", 28, walk, STEPS),
            ("走り1L", 18, run, STEPS), ("ポール下り1L", 30, slide, [])],
    "p84": [("バ1歩き1L", 28, walk, STEPS), ("バ1走り1L", 18, run, STEPS), ("バ1立ち1L", 80, guard_stance, []), ("バ1立ち1アイドリング1", 60, idle, []),
            ("バ1疲れ1L", 70, tired, []), ("バ1喜び1", 36, joy, []), ("バ1ガード1L", 40, block, []), ("バ1ダメージ1", 20, hurt, []), ("バ1死1", 48, fall, []),
            ("バ1死1L", 2, down, []), ("バ1ため1L", 60, charge, []), ("バ1こうげき1", 40, attack, strike(0.45)), ("バ1強こうげき1", 46, attack, strike(0.45)),
            ("バ1ようじゅつ1", 45, cast, strike(0.4444)), ("バ1ひっさつ1", 45, cast, strike(0.4444)), ("バ1回避1", 16, dodge, []),
            ("バ1勝利1", 40, cheer(0, False), []), ("バ1勝利1L", 50, cheer(0, True), [])],
}


def skeleton(rot, move, size):
    """La pose en matrices : {os: (déplacement, matrice)} à appliquer aux points du modèle au repos."""
    world, out = {}, {}
    rest_at = {n: np.array(p, float) for n, _, p in BONES}
    for n, up, p in BONES:
        local = rest_at[n] - (rest_at[up] if up else 0) + np.array(move.get(n, (0, 0, 0)), float)
        m = matrix(quat(*rot.get(n, (0, 0, 0)))) * (np.ones(3) * np.array(size.get(n, 1.0), float))
        t0, m0 = world[up] if up else (np.zeros(3), np.eye(3))
        world[n] = (t0 + m0 @ local, m0 @ m)
        out[n] = (world[n][0] - world[n][1] @ rest_at[n], world[n][1])
    return out


def posed(vertices, frame, outline=0.06):
    """Sommets déplacés par une pose, contour gonflé : (points, normales)."""
    s = skeleton(*frame)
    t, m = np.array([s[b][0] for b in SKIN]), np.array([s[b][1] for b in SKIN])
    w, i = vertices[:, 8:12], vertices[:, 12:16].astype(int)
    p = vertices[:, :3] + vertices[:, 3:6] * outline * vertices[:, 16:17]
    points = (w[:, :, None] * (t[i] + np.einsum("vkab,vb->vka", m[i], p))).sum(1)
    normals = (w[:, :, None] * np.einsum("vkab,vb->vka", m[i], vertices[:, 3:6])).sum(1)
    return points, normals / np.linalg.norm(normals, axis=1, keepdims=True)


def bake(name):
    """Toutes les images d'une archive : positions, rotations, tailles, et ses mouvements."""
    rest = {n: np.array(p, float) for n, _, p in BONES}
    parent = {n: p for n, p, _ in BONES}
    at, clips, P, R, S = 0, [], [], [], []
    for title, frames, f, events in CLIPS[name]:
        clips.append((title, at, at + frames, events))
        for i in range(frames + 1):
            r, m, s = f(i / frames)
            P.append([rest[b] - rest[parent[b]] + np.array(m.get(b, (0, 0, 0)), float) for b in MOVING])
            R.append([quat(*r.get(b, (0, 0, 0))) for b in MOVING])
            S.append([np.ones(3) * np.array(s.get(b, 1.0), float) for b in MOVING])
        at += frames + 1
    return np.array(P), np.array(R), np.array(S), clips, at - 1


def film():
    """La caméra de l'attaque spéciale : 90 images, elle tourne et se rapproche."""
    eye, target = [], []
    for i in range(91):
        k = ease(i / 90)
        a, d = math.radians(-35 + 60 * k), 21 - 6 * k
        eye.append((d * math.sin(a), 4.0 + 4.0 * k, d * math.cos(a)))
        target.append((0, 4.4 + 1.8 * k, 0))
    return eye, target, [(0.7,)] * 91, [(0.0,)] * 91
