"""Écrit les formats du jeu à partir de rien : archives XPCK, modèles, animations, caméras, images.

Rien ici ne vient des fichiers du jeu : seulement la place et le sens des champs, et les identifiants qu'il attend.
Tous les identifiants sont des CRC32 de noms.
"""
import struct
import zlib

import numpy as np


def crc(name):
    return zlib.crc32(name if isinstance(name, bytes) else name.encode())


def pad(b, n=4):
    return b + bytes(-len(b) % n)


# --- compression LZ10 : u32 taille * 8 + 1, puis un octet de drapeaux pour 8 éléments ---------------------
def lz10(data):
    out, seen, i, n = bytearray(struct.pack("<I", len(data) << 3 | 1)), {}, 0, len(data)
    while i < n:
        flags_at, flags = len(out), 0
        out.append(0)
        for bit in range(8):
            if i >= n:
                break
            best, dist = 0, 0
            key = data[i:i + 3]
            for p in reversed(seen.get(key, ())[-24:]):
                if i - p > 4096:
                    break
                k = 3
                while k < 18 and i + k < n and data[p + k] == data[i + k]:
                    k += 1
                if k > best:
                    best, dist = k, i - p
                    if k == 18:
                        break
            if best >= 3 and i + best <= n:
                flags |= 0x80 >> bit
                out += bytes([(best - 3) << 4 | (dist - 1) >> 8, (dist - 1) & 255])
            else:
                best = 1
                out.append(data[i])
            for q in range(i, i + best):
                seen.setdefault(data[q:q + 3], []).append(q)
            i += best
        out[flags_at] = flags
    return bytes(out)


def raw(data):  # non compressé
    return struct.pack("<I", len(data) << 3) + data


# --- archives XPCK (.xc .xv .xa .xr) ------------------------------------------------------------------------
def xpck(files):
    names, data, entries = bytearray(), bytearray(), []
    for name in sorted(files):
        b = files[name]
        entries.append((crc(name), len(names), len(data) // 4, len(b)))
        names += name.encode() + b"\0"
        data += b + bytes(4 - len(b) % 4)
    entries.sort()  # le jeu cherche par CRC
    info = b"".join(struct.pack("<IHHHBB", c, at, off & 0xFFFF, size & 0xFFFF, off >> 16, size >> 16) for c, at, off, size in entries)
    packed = pad(lz10(bytes(names)))
    n, head = len(entries), 20
    a, b = head + len(info), head + len(info) + len(packed)
    return struct.pack("<4sBB5HI", b"XPCK", n & 255, (n - 1).bit_length() << 4 | n >> 8, head // 4, a // 4, b // 4, len(info) // 4,
                       len(packed) // 4, len(data) // 4) + info + packed + bytes(data)


# --- RES.bin : la liste de ce que contient l'archive ----------------------------------------------------------
class Names:
    """Textes de fin de RES.bin."""

    def __init__(self):
        self.data, self.at = bytearray(), {}

    def add(self, name):
        name = name if isinstance(name, bytes) else name.encode()
        if name not in self.at:
            self.at[name] = len(self.data)
            self.data += name + b"\0"
        return self.at[name]


def res(magic, first, second, names):
    """first, second : listes de (type, [éléments]), rangées avant et après."""
    head = 20 + 8 * (len(first) + 1 + len(second) + 1)
    body, tables = bytearray(), bytearray()
    for group in (first, second):
        for kind, items in group:
            tables += struct.pack("<4H", (head + len(body)) // 4, len(items), kind, len(items[0]))
            body += b"".join(items)
        tables += struct.pack("<4H", (head + len(body)) // 4, 0, 9999, 0)
    text = pad(bytes(names.data) + b"\0")
    return lz10(struct.pack("<8s6H", magic, (head + len(body)) // 4, 1, 5, len(first) + 1, 5 + 2 * (len(first) + 1), len(second) + 1)
                + bytes(tables) + bytes(body) + text)


def words(*values):
    return b"".join(struct.pack("<f", v) if isinstance(v, float) else struct.pack("<I", v & 0xFFFFFFFF) for v in values)


# --- images IMGC (.xi) -----------------------------------------------------------------------------------------
ETC_MOD = np.array(((2, 8), (5, 17), (9, 29), (13, 42), (18, 60), (24, 80), (33, 106), (47, 183)))
RGBA8, ETC1 = 0x00, 0x1B


def _etc1(px):
    """16 pixels RGB, ligne par ligne -> 8 octets."""
    px, best, best_error = px.astype(int), 0, None
    for flip in (0, 1):
        side = np.array([(i % 4 if flip else i // 4) >= 2 for i in range(16)])
        mean = [px[side == h].mean(0) for h in (0, 1)]
        for diff in (True, False):
            top, color = (31 if diff else 15), []
            for h in (0, 1):
                c = np.clip(np.rint(mean[h] * top / 255), 0, top).astype(int)
                if diff and h:
                    c = np.clip(np.clip(c, color[0] - 4, color[0] + 3), 0, top)
                color.append(c)
            error, table, bits = 0, [], 0
            for h in (0, 1):
                full = color[h] << 3 | color[h] >> 2 if diff else color[h] * 17
                p = px[side == h]
                tries = np.stack([ETC_MOD[:, 0], ETC_MOD[:, 1], -ETC_MOD[:, 0], -ETC_MOD[:, 1]], 1)  # [table, indice]
                shown = np.clip(full + tries[:, :, None], 0, 255)
                e = ((shown[:, :, None] - p) ** 2).sum(3)  # [table, indice, pixel]
                t = int(e.min(1).sum(1).argmin())
                error += int(e.min(1).sum(1)[t])
                table.append(t)
                for i, m in zip(np.flatnonzero(side == h), e[t].argmin(0)):
                    bits |= int(m >> 1) << (16 + int(i)) | int(m & 1) << int(i)
            if best_error is not None and error >= best_error:
                continue
            hi = 0
            for k in range(3):
                a, b = int(color[0][k]), int(color[1][k])
                hi |= (a << 3 | (b - a) & 7 if diff else a << 4 | b) << (24 - 8 * k)
            hi |= table[0] << 5 | table[1] << 2 | (2 if diff else 0) | flip
            best, best_error = hi << 32 | bits, error
    return struct.pack("<Q", best)


def imgc(image, fmt):
    """Image PIL -> .xi : tuiles de 8 x 8, les identiques une seule fois."""
    a = np.asarray(image.convert("RGBA"))
    h, w = a.shape[:2]
    table, tiles, known = bytearray(), bytearray(), {}
    for y in range(0, h, 8):
        for x in range(0, w, 8):
            t = a[y:y + 8, x:x + 8]
            if fmt == RGBA8 and not t[:, :, 3].any():
                table += b"\xff\xff"
                continue
            if fmt == RGBA8:  # ordre « Z », octets A B G R
                b = b"".join(bytes(t[(i & 1) | (i >> 1 & 2) | (i >> 2 & 4), (i >> 1 & 1) | (i >> 2 & 2) | (i >> 3 & 4)][::-1]) for i in range(64))
            else:
                b = b"".join(_etc1(t[by:by + 4, bx:bx + 4, :3].reshape(16, 3)) for bx, by in ((0, 0), (0, 4), (4, 0), (4, 4)))
            if b not in known:
                known[b] = len(tiles) // len(b)
                tiles += b
            table += struct.pack("<H", known[b])
    table, tiles = lz10(bytes(table)), lz10(bytes(tiles))
    bits = 32 if fmt == RGBA8 else 4
    head = struct.pack("<8sH4BH2H4I", b"IMGC00\0\0", 0x30, fmt, 1, 1, bits, bits * 8, w, h, 0x30, 0x10030, 0x48, 3).ljust(0x34, b"\0")
    return pad(head + struct.pack("<5I", len(table), len(pad(table)), len(tiles), 0, 0) + pad(table) + tiles)


# --- maillages XMPR (.prm) ---------------------------------------------------------------------------------------
def strip(faces):
    """Des triangles -> une seule bande, chaque face gardant son sens. Les sauts sont des triangles plats."""
    edges, left, out = {}, dict.fromkeys(range(len(faces))), []
    for i, (a, b, c) in enumerate(faces):
        for e in ((a, b, c), (b, c, a), (c, a, b)):
            edges.setdefault(e[:2], []).append((i, e[2]))

    def follow(i, turn):
        """La bande la plus longue à partir d'une face, en commençant par son sommet « turn »."""
        run, used = [*faces[i][turn:], *faces[i][:turn]], {i}
        while True:
            a, b = run[-2:]  # une face sur deux est lue à l'envers dans une bande
            n = next(((k, c) for k, c in edges.get((a, b) if len(run) % 2 == 0 else (b, a), ()) if k in left and k not in used), None)
            if n is None:
                return run, used
            used.add(n[0])
            run.append(n[1])

    while left:
        run, used = max((follow(next(iter(left)), t) for t in range(3)), key=lambda r: len(r[0]))
        for i in used:
            del left[i]
        if out:
            out += [out[-1], run[0]]
            if len(out) % 2:
                out.append(run[0])
        out += run
    return out


FIXED = {1: (1.0, 1.0, 1.0, 1.0), 2: (0.0, 0.0, 0.0, 1.0)}  # valeur d'un attribut absent des sommets


def vertices_block(v, layout):
    """layout : [(attribut, nombre de valeurs)], dans l'ordre des colonnes. 0 valeur : l'attribut vaut FIXED pour tous les sommets."""
    att, at, fixed = bytearray(40), 0, b""
    for i, n in layout:
        if not n:
            att[4 * i:4 * i + 4] = bytes((4, len(fixed), 16, 1))
            fixed += words(*FIXED[i])
        else:
            att[4 * i:4 * i + 4] = bytes((n, at, 4 * n, 2))
            at += 4 * n
    assert at == 4 * v.shape[1]
    a, f, d = pad(lz10(bytes(att))), pad(lz10(fixed)), pad(lz10(v.tobytes()))
    return struct.pack("<4s4HI", b"XPVB", 16, 16 + len(a), 16 + len(a) + len(f), at, len(v)) + a + f + d


def index_block(kind, idx):
    """kind : 0 = triangles séparés, 2 = une bande."""
    return struct.pack("<4s2HI", b"XPVI", kind, 12, len(idx)) + pad(lz10(struct.pack(f"<{len(idx)}H", *idx)))


def mesh(name, material, node, group, vertices, faces, layout, bones, kind):
    v = np.asarray(vertices, "<f4")
    xpvb, xpvi = vertices_block(v, layout), index_block(2, strip(faces))
    xprm = struct.pack("<4s4I", b"XPRM", 20, len(xpvb), 20 + len(xpvb), len(xpvi)) + xpvb + xpvi
    lo, hi = v[:, :3].min(0), v[:, :3].max(0)
    info = words(crc(name), crc(material), group, crc(node), len(faces), 0, *map(float, (lo + hi) / 2), *map(float, (hi - lo) / 2), 0, kind,
                 len(bones), 0, 0, 0, 0)
    nodes = words(*map(crc, bones))
    n1, n2 = name.encode(), material.encode()
    at_info = 0x40 + len(xprm)
    at_nodes = at_info + len(info)
    at_n1 = at_nodes + len(nodes)
    at_n2 = at_n1 + len(n1) + 4 - len(n1) % 4
    head = struct.pack("<4s15I", b"XMPR", 0x40, len(xprm), at_info, at_nodes, 0, at_nodes, 0, at_nodes, 0, at_nodes, len(nodes), at_n1,
                       len(n1) + 1, at_n2, len(n2) + 1)
    return head + xprm + info + nodes + pad(n1 + b"\0") + pad(n2 + b"\0")


def bone(name, parent, local, world):
    """Os sans rotation au repos : position par rapport au parent, puis dans le modèle."""
    one = (1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0)
    return words(crc(name), crc(parent) if parent else 0, 4, *map(float, local), *one, 1.0, 1.0, 1.0, *one, *(-float(x) for x in world), *one,
                 *map(float, world))


# --- animations XMTN (.mtn3) et leur liste (.mtninf2) ---------------------------------------------------------------
TAKE = "out_00"


def keys_needed(values):
    """Les images où la valeur change, et leurs voisines : le jeu relie les autres en ligne droite."""
    n = len(values)
    if (values == values[0]).all():
        return [0]
    return [i for i in range(n) if i in (0, n - 1) or (values[i] != values[i - 1]).any() or (values[i] != values[i + 1]).any()]


def motion(bones, position, rotation, scale, last):
    """position, rotation (quaternions x y z w), scale : [image, os, composantes]."""
    data, offsets = bytearray(), []
    for values, small in ((position, False), (rotation, True), (scale, False)):
        for b in range(len(bones)):
            v = np.rint(values[:, b] * 32767).astype("<i2") if small else np.round(values[:, b], 5).astype("<f4")
            ks = keys_needed(v)
            info = len(data)
            data += pad(struct.pack("<HBB", b, len(ks) & 255, 0x20 | len(ks) >> 8) + struct.pack(f"<{len(ks)}H", *ks))
            offsets.append((info, info + 4, len(data), 0))
            data += v[ks].tobytes()
    n, frames = len(bones), last
    tables = b"".join(struct.pack("<4H", *t) for t in ((0x0201, 0x0300, 0, frames), (0x0102, 0x0400, 0, frames), (0x0203, 0x0300, 0, frames), (0, 0, 0, 0)))
    blob = words(*map(crc, bones)) + tables + bytes(data) + bytes(48)  # le jeu laisse toujours 48 octets vides à la fin
    start = 4 * n + 32
    head = struct.pack("<4s2H9I", b"XMTN", 0x30, 0x38, start, 0, len(data), 0, n, n, n, 0, n) + struct.pack("<I40s", crc(TAKE), TAKE.encode().ljust(40, b"\0"))
    head += struct.pack("<I4H", frames, 4 * n, 4 * n + 8, 4 * n + 16, 4 * n + 24) + b"".join(struct.pack("<4I", *o) for o in offsets)
    record = struct.pack("<2H4I2HI", 0, 1, 0, 44, len(head), len(blob), 4, len(offsets), n)
    return head + pad(lz10(blob)), record


def motion_list(clips):
    """clips : [(nom japonais, première image, dernière image, [(moment de 0 à 1, événement)])]."""
    heads, bodies = bytearray(), bytearray()
    for name, first, last, events in clips:
        sjis = name.encode("shift_jis")
        heads += struct.pack("<4s5I", b"MINF", 0, len(bodies), 0, 0, len(events))
        bodies += struct.pack("<I40s4IfI", crc(sjis), sjis, crc(TAKE), 0, first, last, 0.5, 0)
        if events:
            bodies += bytes(16 * len(events)) + b"".join(struct.pack("<fII", t, 0, e) for t, e in events)
    b = bytes(heads + bodies)
    return b, struct.pack("<2H4I2HI", 0, len(clips), 0, len(heads), len(b), 0, sum(len(c[3]) for c in clips), sum(1 for c in clips if c[3]), 0)


# --- caméra (.cmr2) ------------------------------------------------------------------------------------------------
CAMERA = 0x2C74D0AF  # la caméra que le jeu demande dans ces fichiers


def camera(eye, target, fov, roll):
    """Une valeur par image pour chaque piste. Renvoie les fichiers de l'archive .xv."""
    last = len(eye) - 1
    none = 0xDFA7BBDA
    head = struct.pack("<4s7I", b"XCMA", 0x20, 0x18, 1, 1, 1, 1, 0) + struct.pack("<4If5I3I", CAMERA, 0, last, 2, 0.5, 0, 12, 28, 80, 0, none, none, none)
    head += struct.pack("<6H", 40, 48, 56, 64, 72, 0)
    head += b"".join(struct.pack("<4H", *t) for t in ((0x0201, 0x0300, 0, last),) * 2 + ((0x0201, 0x0100, 0, last),) * 2) + bytes(8)
    for who, values in ((0xFFFF, eye), (1, target), (0, fov), (0, roll)):
        v = np.asarray(values, "<f4")
        keys = pad(struct.pack("<HBB", who, len(v), 0x20) + struct.pack(f"<{len(v)}H", *range(len(v))))
        packed = pad(lz10(keys + v.tobytes()))
        head += struct.pack("<4I", 16, 4, len(keys), 16 + len(packed)) + packed
    return {"000.cmr2": head, "CMR.bin": raw(struct.pack("<4s2H2I", b"XCMT", 8, 1, CAMERA, 0))}
