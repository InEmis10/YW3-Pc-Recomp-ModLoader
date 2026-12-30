"""Fabrique les gabarits de Yo-kai : tout ce qu'un personnage demande, dessiné et animé ici, sans rien prendre au jeu.

    python tools/gabarits/faire_gabarits.py [dossier]        (demande numpy et Pillow)

Écrit dans data/template/yokai. L'éditeur s'en sert pour chaque élément qu'on n'a pas choisi en créant un Yo-kai.
"""
import math
import os
import struct
import sys

import numpy as np
from PIL import Image, ImageChops, ImageDraw

import poupee as doll
from l5 import (ETC1, RGBA8, Names, bone, camera, crc, imgc, index_block, lz10, mesh, motion, motion_list, pad, res, vertices_block, words, xpck)
from rendu import render

NAME = "y000000"
SCENE, SKIN_MAT, TEXTURE = "DefaultLib.Scene_Material", f"DefaultLib.{NAME}_01_01", f"{NAME}_01"
SKIN_MESH, BOX_MESH, PROJ = f"{NAME}_output.skin1", f"{NAME}_output.col01", f"{SKIN_MAT}_texproj0"


# --- modèle ---------------------------------------------------------------------------------------------------
def value(name, v):
    """Un réglage (.cmn) : nombre à virgule, entier, ou réglage étendu."""
    if name in ("HEIGHT", "COLLISION_CHARA"):
        return words(0, crc(name), 0x10005, float(v), 0)
    return words(v, crc(name), 0 if isinstance(v, float) else 1)


def values(settings):
    """Fichiers .cmn et leur liste, rangés par CRC."""
    files, items = {}, []
    for i, name in enumerate(sorted(settings, key=crc)):
        files[f"{i:03}.cmn"] = value(name, settings[name])
        items.append(words(crc(name), 0x80014 if name in ("HEIGHT", "COLLISION_CHARA") else 0))
    return files, (200, items)


def texture_slot(name, at, sx=1.0, sy=1.0, tex=None, link=None):
    """Matière d'un RES.bin : son nom, sa texture, et trois placements de texture au repos."""
    one = [1.0, 0.0, 0.0] * 4 + [1.0]
    floats = ([sx, sy, 0.0, 0.0] + [1.0, 0.0, 0.0] * 3 + [1.0] + one * 4)[:50]
    return words(crc(name), at, crc(name) if link is None else 0, crc(name) if link is None else link, crc(tex) if tex else 0, 1 if tex else 0, *floats)


def light_table(curve):
    """256 valeurs, puis l'écart entre chacune et la suivante."""
    v = np.array([curve(i) for i in range(256)], "<f4")
    d = np.append(v[1:] - v[:-1], v[0] - v[-1]).astype("<f4")
    d[np.abs(d) > 0.2] = 0  # un saut n'est pas une pente
    return struct.pack("<8s2I", b"LUTC00\0\0", 0x100000, 0) + pad(lz10(v.tobytes() + d.tobytes()))


def material(name, lit):
    p = [0] * 58
    if lit:
        for i, v in {0: 1, 4: 1, 7: 1, 8: 1, 9: 1, 10: 2, 11: 3, 12: 4, 13: 3, 14: 2, 15: 3, 16: 3, 17: 2, 21: 1, 32: 1.0, 33: 1.0, 34: 1.0, 41: 0.15,
                     42: 0.12, 43: 0.12, 44: 1.0, 45: 1.0, 46: 1.0}.items():
            p[i] = v
    else:
        for i, v in {10: 3, 11: 3, 12: 4, 13: 3, 14: 3, 15: 3, 16: 3, 32: 0.3, 33: 0.3, 34: 0.3, 38: 0.7, 39: 0.7, 40: 0.7, 41: 1.0, 42: 1.0,
                     43: 1.0}.items():
            p[i] = v
    p[57] = crc(name)
    body = pad(lz10(words(*p)))
    if not lit:
        return struct.pack("<8s8H", b"MTRC00\0\0", 24, 0, 0, 0, 0, 0, 0, 0) + body

    def rim(u):  # u de -1 à 1 : presque rien de face, un peu de lumière au bord
        return 0.05 * (u + 1) if u < 0 else 0.05 + 0.42 * u ** 2.4

    tables = [light_table(lambda i: math.cos(math.pi / 2 * min(1.0, i / 116))), light_table(lambda i: rim(i / 127.5 - 1)),
              light_table(lambda i: rim((i if i < 128 else i - 256) / 128))]
    at = [24 + len(body)]
    for t in tables[:-1]:
        at.append(at[-1] + len(t))
    return struct.pack("<8s8H", b"MTRC00\0\0", 24, at[0], 0, 0, at[1], at[2], 0, 0) + body + b"".join(tables)


def draw_mode(lit):
    none = 0xFFFFFFFF
    first = (0xFFFF01FF, 0x01FFFFFF, 0x01FFFF00) if lit else (none,) * 3
    return struct.pack("<8sI", b"ATRC01\0\0", 12) + pad(lz10(words(0x3C, *first, *(none,) * 4, -1.0, -1.0, *(none,) * 5)))


def outline(meshes):
    settings = words(0x9403D369, 0, len(meshes), 0.025, 5.0, 1, 1.0, 1.0, 1.0, 1.0, 1, 0, 1.0, 1.0, 1.0, 1.0, 100.0, 60.0, 96000.0, 0.5, 0, 1, 1, 0.0025,
                     0.5, 0.4, 10.0, 60.0, 0, 0, 1)
    body = pad(lz10(settings + words(*map(crc, meshes))))
    blends = [struct.pack("<8s2H", b"CMBC00\0\0", 12, 1) + pad(lz10(bytes.fromhex(f"{k}020100 00000101 00000000" * 2 + "ffffffff 00000000")))
              for k in ("01", "03")]
    a = 32 + len(body)
    return struct.pack("<4s7I", b"XCSL", 32, len(settings), 4 * len(meshes), a, len(blends[0]), a + len(blends[0]), len(blends[1])) + body + b"".join(blends)


def model(texture):
    files, names = {}, Names()
    m = doll.model()
    v, faces = m.arrays()
    box, box_faces = doll.collision()
    files["000.prm"] = mesh(SKIN_MESH, SKIN_MAT, "skin1", 0x9A0293E0, v, faces, [(0, 3), (1, 0), (2, 3), (4, 2), (7, 4), (8, 4), (9, 4)], doll.SKIN, 1)
    files["001.prm"] = mesh(BOX_MESH, SCENE, "col01", 0x170A9E15, box, box_faces, [(0, 3), (1, 0), (2, 0)], [], 2)
    order = [b[0] for b in doll.BONES]
    at = {n: np.array(p, float) for n, _, p in doll.BONES}
    for i, (n, up, p) in enumerate(doll.BONES):
        files[f"{i:03}.mbn"] = bone(n, up, at[n] - (at[up] if up else 0), p)
    files["000.xi"] = imgc(texture, ETC1)
    files["000.atr"], files["001.atr"] = draw_mode(False), draw_mode(True)
    files["000.mtr"], files["001.mtr"] = material(NAME + SCENE, False), material(NAME + SKIN_MAT, True)
    files["000.sil"] = outline([SKIN_MESH])
    files["000.txp"] = words(crc(PROJ), crc(SKIN_MAT), 0, 0, 0, 0, 0, 1.0, 1.0)
    head = order.index("c_head")  # le regard : la tête suit, de haut en bas puis de gauche à droite
    files["000.lkat"] = words(crc("HEAD"), 12.0, 12.0, 2.27, 0, 0, 0, head, 1, 2, 0.2, -0.3, 1.0, 1.0, head, 0, 1, 0.8, -0.8, 1.0, 1.0, head, 1, 3)
    size = v[:, :3].max(0) - v[:, :3].min(0)
    cmn, listed = values({"HEIGHT": doll.HEIGHT, "COLLISION_CHARA": 3.0, "bb_size_x": float(size[0] / 2), "bb_size_y": float(size[1] / 2),
                          "bb_size_z": float(size[2] / 2 + 0.8), "bb_size_x_direct": 8.0, "bb_size_y_direct": doll.HEIGHT, "bb_size_z_direct": 7.0,
                          "bb_pos_x": 0.0, "bb_pos_y": 0.0, "bb_pos_z": 0.0, "bb_ref_bone": crc("c_c1"), "base_scale": 1.0, "mesh_sort": 2,
                          "chr_flag": 16, "flw_cmr_type": 0})
    files |= cmn
    names.add(SCENE)
    skin_at, tex_at = names.add(SKIN_MAT), names.add(TEXTURE)
    for n in (SKIN_MESH, BOX_MESH, *order, "#new_000", PROJ, *cmn_names(listed), "HEAD"):
        names.add(n)
    mats = [words(crc(SCENE), 0), words(crc(SKIN_MAT), skin_at)]
    first = [(220, mats), (230, mats), (240, [words(crc(TEXTURE), tex_at, 1283, 0, 0)]),
             (290, [texture_slot(SCENE, 0), texture_slot(SKIN_MAT, skin_at, tex=TEXTURE)])]
    second = [(100, [words(crc(n), 0) for n in (SKIN_MESH, BOX_MESH)]), (110, [words(crc(n), 0) for n in order]), (120, [words(crc("#new_000"), 0)]),
              (140, [words(crc(PROJ), 0)]), listed, (460, [words(crc("HEAD"), 0x20000)])]
    files["RES.bin"] = res(b"CHRC02\0\0", first, second, names)
    return xpck(files)


KNOWN = {crc(n): n for n in ("HEIGHT", "COLLISION_CHARA", "bb_size_x", "bb_size_y", "bb_size_z", "bb_size_x_direct", "bb_size_y_direct", "bb_size_z_direct",
                             "bb_pos_x", "bb_pos_y", "bb_pos_z", "bb_ref_bone", "base_scale", "scale_base_one", "mesh_sort", "chr_flag", "flw_cmr_type")}


def cmn_names(listed):
    return [KNOWN[struct.unpack_from("<I", x)[0]] for x in listed[1]]


# --- mouvements et caméra -----------------------------------------------------------------------------------------
def moves(kind):
    p, r, s, clips, last = doll.bake(kind)
    files, names = {}, Names()
    files["000.mtn3"], body = motion(doll.MOVING, p, r, s, last)
    files["000.mtninf2"], listing = motion_list(clips)
    cmn, listed = values({"bb_size_x_direct": 0.0, "bb_size_y_direct": 0.0, "bb_size_z_direct": 0.0, "bb_pos_x": 0.0, "bb_pos_y": 0.0, "bb_pos_z": 0.0,
                          "bb_ref_bone": crc("c_c1"), "base_scale": 1.0, "scale_base_one": 15.0, "mesh_sort": 2, "chr_flag": 0, "flw_cmr_type": 0})
    files |= cmn
    for n in (*cmn_names(listed), "out_00", *(c[0].encode("shift_jis") for c in clips)):
        names.add(n)
    files["RES.bin"] = res(b"CHRC02\0\0", [], [listed, (301, [body]), (401, [listing])], names)
    return xpck(files)


# --- images -----------------------------------------------------------------------------------------------------------
_shape = None


def picture(size, face="normal", frame=None, eye=(4.5, 6.6, 19), target=(0, 6.0, 0), fov=0.42):
    global _shape
    if _shape is None:
        _shape = doll.model().arrays()
    v, faces = _shape
    p, n = doll.posed(v, frame or doll.pose())
    return render(p, n, v[:, 6:8], faces, doll.texture(face), size, eye, target, fov, v[:, 16])


HELLO = doll.pose({"r_a2": (0, 0, -80), "r_a3": (0, 0, -20), "l_a2": (0, 0, 22), "c_head": (0, 0, 5), "c_hir1": (0, 0, -10)})
FACES = [  # une expression par case de la planche
    ("normal", doll.pose({"c_head": (0, 0, 3), "l_a2": (0, 0, 12), "r_a2": (0, 0, -12)})), ("content", HELLO),
    ("fache", doll.pose({"c_c1": (8, 0, 0), "l_a2": (-40, 0, 40), "r_a2": (-40, 0, -40), "c_head": (6, 0, 0)})),
    ("etonne", doll.pose({"l_a2": (0, 0, 78), "r_a2": (0, 0, -78), "c_c1": (-6, 0, 0), "c_hir1": (1, 0, 0)}, None, {"c_hir1": 1.25}))]


def portrait():
    """La planche des quatre expressions et l'archive qui dit laquelle montrer."""
    sheet = Image.new("RGBA", (256, 256))
    for i, (face, frame) in enumerate(FACES):
        sheet.paste(picture(128, face, frame, (3.6, 6.0, 19), (0, 5.2, 0), 0.5), (i % 2 * 128, i // 2 * 128))
    shown = [0, 2, 1, 2, 3, 3, 0, 1]  # normal, sérieux, joie, colère, inquiet, surprise, puis deux autres
    kinds = ["普", "真剣", "喜", "怒", "異", "驚", "他1", "他2"]
    group, part_group = 0x8D5FC0DB, 0x24DC7F35
    names = Names()
    names.add("face")
    files, rows = {"000.xi": imgc(sheet, RGBA8)}, []
    parts = [f"#01{i + 1:02}_01 0" for i in range(8)]
    seqs, clips = [f"01{i + 1:02}_01" for i in range(8)], [f"01_{i + 1:02}_{k}".encode("shift_jis") for i, k in enumerate(kinds)]
    for i, cell in enumerate(shown):
        u, v = cell % 2 * 128.0, cell // 2 * 128.0
        rows += [(x, y, 8.0, u + x, v + y) for y in (0.0, 128.0) for x in (0.0, 128.0)]
        a = 4 * i
        files[f"{i:03}.pbi"] = index_block(0, [a, a + 2, a + 1, a + 3, a + 1, a + 2])
    files["000.pvb"] = vertices_block(np.array(rows, "<f4"), [(0, 3), (1, 0), (4, 2)])
    names.add(parts[0])
    names.add("#CHP")
    for n in (*parts, *seqs, *clips):
        names.add(n)
    frame = (8.0, 128.0, 128.0, 8.0)
    first = [(240, [words(crc("face"), 0, 0, 0, 0)]), (290, [texture_slot(parts[0], names.at[parts[0].encode()], 1 / 256, 1 / 256, "face", group)])]
    second = [(100, [words(crc("#CHP"), names.at[b"#CHP"])]),
              (200, [words(crc(n), names.at[n.encode()], part_group, crc(parts[0]), crc("#CHP"), 0, 0, *frame, 0, 0, 0, 0) for n in parts]),
              (300, [words(crc(n)) for n in parts]),
              (310, [words(crc(n), 1 << 16 | names.at[n.encode()], 0, 0, *frame) for n in seqs]),
              (400, [words(crc(n), 60, 0, 0, 0) for n in seqs]),
              (410, [words(crc(n), 1 << 16 | names.at[n], 0, 0, 0, 0, 0, 0, *frame) for n in clips])]
    files["RES.bin"] = res(b"ANMC00\0\0", first, second, names)
    return xpck(files), sheet


def disc(size, r, color, k=4):
    im = Image.new("RGBA", (size * k, size * k))
    c = size * k / 2
    ImageDraw.Draw(im).ellipse((c - r * k, c - r * k, c + r * k, c + r * k), fill=color)
    return im.resize((size, size), Image.LANCZOS)


def ring(size, outer, inner):
    """Anneau de métal brossé, avec un cran tous les 30 degrés comme un rapporteur."""
    y, x = np.mgrid[0:size * 2, 0:size * 2] / 2 - size / 2 + 0.25
    r, a = np.hypot(x, y), np.arctan2(y, x)
    edge = (r - inner) / (outer - inner)
    light = 168 + 46 * np.cos(a + 2.3) + 26 * np.sin(np.pi * np.clip(edge, 0, 1))
    step = np.degrees(a) % 30
    notch = (np.minimum(step, 30 - step) < 1.3) & (edge > 0.3) & (edge < 0.7)
    light = np.where(notch, 92, light)
    light = np.where((edge < 0.09) | (edge > 0.93), 58, light)
    on = (edge >= 0) & (edge <= 1)
    c = np.clip(light, 0, 255)
    a4 = np.stack([c, c, np.clip(c * 1.04, 0, 255), on * 255.0], 2).astype(np.uint8)
    return Image.fromarray(a4, "RGBA").resize((size, size), Image.LANCZOS)


def rays(size, r):
    """Fond de médaille : rayons clairs sur bleu canard."""
    y, x = np.mgrid[0:size, 0:size] - size / 2 + 0.5
    on = (np.degrees(np.arctan2(y, x)) % 30 < 15)[:, :, None]
    c = np.where(on, doll.TEAL, (86, 190, 186)) * (1.08 - 0.25 * np.hypot(x, y) / r)[:, :, None]
    im = Image.fromarray(np.clip(c, 0, 255).astype(np.uint8)).convert("RGBA")
    im.putalpha(disc(size, r, (0, 0, 0, 255)).getchannel("A"))
    return im


def medal(size):
    """Dessin de médaille : anneau, rayons, et le personnage qui salue."""
    k = size / 256
    out = Image.new("RGBA", (size, size))
    out.alpha_composite(disc(size, 126 * k, (30, 32, 42, 255)))
    out.alpha_composite(rays(size, 104 * k))
    who = picture(int(200 * k), "content", HELLO, (3.6, 6.0, 19), (0, 5.4, 0), 0.5)
    inside = disc(size, 103 * k, (0, 0, 0, 255)).getchannel("A")
    layer = Image.new("RGBA", (size, size))
    layer.paste(who, ((size - who.width) // 2, int(30 * k)))
    layer.putalpha(ImageChops.multiply(layer.getchannel("A"), inside))
    out.alpha_composite(layer)
    out.alpha_composite(ring(size, 126 * k, 102 * k))
    return out


def big_medal():
    """Les quatre images de la grande médaille : face, dos, reflet, masque de l'anneau."""
    def flat(im, color):
        base = Image.new("RGBA", im.size, (*color, 255))
        base.alpha_composite(im)
        return base

    front = flat(medal(256), (142, 142, 142))
    back = Image.new("RGBA", (256, 256))
    back.alpha_composite(rays(256, 104).rotate(7.5))
    square = Image.new("RGBA", (256, 256))
    d = ImageDraw.Draw(square)
    d.ellipse((74, 74, 182, 182), fill=(*doll.CREAM, 255), outline=(60, 62, 72, 255), width=3)
    d.polygon(((98, 160), (160, 160), (98, 92)), fill=(*doll.CORAL, 255), outline=(60, 62, 72, 255))
    d.polygon(((110, 148), (133, 148), (110, 123)), fill=(*doll.CREAM, 255), outline=(60, 62, 72, 255))
    back.alpha_composite(square)
    back.alpha_composite(ring(256, 126, 102))
    y, x = np.mgrid[0:64, 0:64] / 63 * 2 - 1
    g = 14 + 215 * np.exp(-(x / 0.75) ** 2 - ((y + 0.08) / 0.24) ** 2) + 90 * np.exp(-((x - 0.45) ** 2 + (y + 0.4) ** 2) / 0.03)
    shine = Image.fromarray(np.clip(g, 0, 255).astype(np.uint8)).convert("RGBA")
    y, x = np.mgrid[0:256, 0:256] - 127.5
    r = np.hypot(x, y)
    g = np.select([r > 126, r > 105, r > 101], [255, 206 + 14 * np.cos(np.arctan2(y, x) + 2.3), 255], 226)
    mask = Image.fromarray(g.astype(np.uint8)).convert("RGBA")
    names = Names()
    images = [front, flat(back, doll.TEAL), shine, mask]
    slots = [f"i000000_{i + 1:02}" for i in range(4)]
    files = {f"{i:03}.xi": imgc(im, ETC1) for i, im in enumerate(images)}
    files["RES.bin"] = res(b"RESC01\0\0", [(240, [words(crc(n), names.add(n), 1283, 0, 0) for n in slots])], [], names)
    return xpck(files), front


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(here, "..", "..", "data", "template", "yokai")
    os.makedirs(out, exist_ok=True)

    def save(name, what):
        path = os.path.join(out, name)
        if isinstance(what, bytes):
            with open(path, "wb") as f:
                f.write(what)
        else:
            what.save(path, optimize=True)
        print(f"{name:32} {os.path.getsize(path):7} octets", flush=True)

    skin = doll.texture()
    save("texture.png", skin)
    save(f"{NAME}_p00.xc", model(skin))
    for kind in doll.CLIPS:
        save(f"{NAME}_{kind}.xc", moves(kind))
    save(f"{NAME}_p20_29000s_spi.xv", xpck(camera(*doll.film())))
    save("visage.png", picture(64, "normal", None, (2.6, 7.0, 19), (0, 6.35, 0), 0.31))
    save("medaille.png", medal(64))
    save("portrait.xa", portrait()[0])
    save("grande.xr", big_medal()[0])


if __name__ == "__main__":
    main()
