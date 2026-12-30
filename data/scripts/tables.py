r"""Cherche et montre les données du jeu, pour écrire des patchs (patches\*.json) sans deviner.

    python tables.py tables                              les tables qui ont un nom ("table": "objets")
    python tables.py colonnes [LIGNE]                    les noms de colonnes d'une ligne
    python tables.py chercher jibanyan                   tout ce qui porte ce nom, avec son identifiant
    python tables.py fiche "item:Riz à la prune"         toutes les valeurs de sa ligne, en clair
    python tables.py lignes boutiques SHOP_CONFIG_INFO   les lignes d'une table (--ou objet=item:Carotte, --max 50)
    python tables.py lignes "data/res/map/t101g00/*.pck" ENCOUNT_CHARA --dans "*_enc_0*"
    python tables.py utilise "yokai:Jibanyan"            où cet identifiant apparaît (tables, boutiques, cartes)
    python tables.py fichiers "data/menu/item_icon/item_00*"
    python tables.py icones                              les cases d'icônes qu'aucun objet n'utilise
    python tables.py image data/menu/item_icon/item_0030.xi hamburger.png

La ROM est celle de Data\LastGame.txt, ou --rom "chemin.3ds". Lecture seule. Une image extraite vient du
jeu : garde-la pour toi, ne la mets pas dans un mod que tu distribues.
"""
import argparse
import fnmatch
import re
import struct
import sys
import unicodedata
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from gen_gui_paths import GAME_DIR, Rom, arc0_files, decompress  # noqa: E402

HERE = Path(__file__).resolve().parent
COLUMN_FILES = [HERE.parent / "colonnes.txt", HERE / "colonnes.txt"]
u32 = lambda b, o: struct.unpack_from("<I", b, o)[0]
crc = lambda s: zlib.crc32(s.encode("utf-8")) & 0xFFFFFFFF


# --- noms des colonnes (data/colonnes.txt, le même fichier que le lanceur) ----------------------------
def read_columns():
    rows, tables, current = {}, {}, []
    text = next(p for p in COLUMN_FILES if p.exists()).read_text(encoding="utf-8")
    for line in text.splitlines():
        line, _, about = line.partition(" : ")
        words = line.split()
        if not words or words[0].startswith("#"):
            continue
        if words[0] == "table":
            tables[words[1]] = words[3]
        elif words[0] == "ligne":
            current = words[1:]
        else:
            values, n = {}, 0
            for one in words[2].strip("{}").split("|") if len(words) > 2 else []:
                if "=" in one:
                    n, one = int(one.split("=")[0]), one.split("=")[1]
                values[n] = one
                n += 1
            for row in current:
                rows.setdefault(row, {})[int(words[0])] = (words[1].rstrip("?"), words[1].endswith("?"), values, about)
    return rows, tables


COLUMNS, TABLES = read_columns()


# --- la ROM -------------------------------------------------------------------------------------------
class Game:
    def __init__(self, path):
        self.rom = Rom(path)
        self.files = {}
        for name, base in self.rom.root_files().items():
            if name.endswith(".fa"):
                for p, off, size in arc0_files(self.rom, base, "data/"):
                    self.files.setdefault(p, (off, size))
        self._names = None

    def read(self, path):
        off, size = self.files[path]
        return self.rom.read(off, size)

    def glob(self, pattern):
        """« * » : n'importe quels caractères sauf « / », comme dans un patch."""
        rx = re.compile("[^/]*".join(re.escape(p) for p in pattern.split("*")) + r"\Z")
        return sorted(p for p in self.files if rx.match(p))

    def table(self, name):
        """Fichiers d'une table nommée, ou d'un chemin."""
        found = self.glob(TABLES.get(name, name))
        if not found:
            sys.exit(f"« {name} » : ni une table ({', '.join(TABLES)}), ni un fichier du jeu")
        return found

    # nom -> fiches, comme gameNames.h
    KINDS = [("item", "objets", None, 1, 14, "item", "item"),
             ("base", "yokai_base", ("CHARA_BASE_YOKAI_INFO", "CHARA_BASE_INFO"), 4, 10, "chara", "chara_desc"),
             ("yokai", "yokai", ("CHARA_PARAM_INFO",), None, None, "chara", "chara_desc"),
             ("skill", "attaques", ("SKILL_CONFIG_INFO",), 3, 4, "skill", "skill_desc"),
             ("ability", "capacites", ("CHARA_ABILITY_CONFIG_INFO",), 1, 2, "chara_ability", "chara_ability")]

    def names(self):
        """[(sorte, nom, id, numéro ou None, table, ligne, valeurs)] de toutes les fiches qui ont un nom."""
        if self._names is not None:
            return self._names
        out, bases = [], {}
        for kind, table, rows, col, _, texts, _ in self.KINDS:
            nouns = {}
            for path in self.glob(f"data/res/text/{texts}_text_*.cfg.bin"):
                for key, v, _ in cfg_rows(self.read(path)):
                    if key == "NOUN_INFO" and len(v) > 5 and v[5]:
                        nouns.setdefault(v[0], v[5])
            cards = []
            for path in self.table(table):
                for key, v, _ in cfg_rows(self.read(path)):
                    if (key not in rows) if rows else len(v) < 15:
                        continue
                    if kind == "base" and key == "CHARA_BASE_YOKAI_INFO":
                        bases.setdefault(v[0], v[4])
                    name = nouns.get(bases.get(v[1]) if kind == "yokai" else v[col])
                    if name:
                        cards.append((name, v[0], table, key, v))
            seen, total = {}, {}
            for name, *_ in cards:
                total[normalize(name)] = total.get(normalize(name), 0) + 1
            for name, ident, tb, key, v in cards:
                k = normalize(name)
                seen[k] = seen.get(k, 0) + 1
                out.append((kind, name, ident, seen[k] if total[k] > 1 else None, tb, key, v))
        self._names = out
        return out

    def by_id(self):
        """identifiant -> "item:Riz à la prune" (yokai avant base : un identifiant n'a qu'une fiche par sorte)."""
        out = {}
        for kind, name, ident, nth, *_ in self.names():
            out.setdefault(ident, f"{kind}:{name}" + (f"#{nth}" if nth else ""))
        return out

    def ident(self, ref):
        """"item:...", "0x...", "crc:..." ou nombre -> identifiant."""
        if ref.startswith("0x"):
            return int(ref, 16)
        if ref.startswith("crc:"):
            return crc(ref[4:])
        kind, _, name = ref.partition(":")
        if not name:
            return None
        name, _, nth = name.partition("#")
        hits = [c for c in self.names() if c[0] == kind and normalize(c[1]) == normalize(name)]
        if not hits:
            near = sorted({c[1] for c in self.names() if c[0] == kind and normalize(name) in normalize(c[1])})
            sys.exit(f"« {ref} » : nom inconnu" + (f" (proches : {', '.join(near[:6])})" if near else ""))
        return hits[int(nth or 1) - 1][2]


def normalize(s):
    """« Riz à la prune », « RIZ_A_LA_PRUNE » -> « riz_a_la_prune »."""
    s = re.sub(r"<[^>]*>", "", s).replace("œ", "oe").replace("Œ", "oe").replace("æ", "ae").replace("Æ", "ae")
    s = "".join(c for c in unicodedata.normalize("NFD", s) if not unicodedata.combining(c)).lower()
    return re.sub(r"[\s!-/:-@\[-`{-~’‘–—…«»\u00a0]+", "_", s).strip("_")


ROW_NAMES = {}


def cfg_rows(b):
    """[(nom de la ligne, valeurs, types)] : textes décodés, entiers sans signe, flottants."""
    if len(b) < 16 or u32(b, 4) > len(b):
        b = decompress(b)
    n, so, sl = u32(b, 0), u32(b, 4), u32(b, 8)
    strs, p = b[so:so + sl], 16
    t = (so + sl + 15) & ~15
    if t + 16 <= len(b):  # table des noms de lignes
        for i in range(u32(b, t + 4)):
            at = t + u32(b, t + 8) + u32(b, t + 16 + i * 8 + 4)
            ROW_NAMES[u32(b, t + 16 + i * 8)] = b[at:b.index(b"\0", at)].decode("ascii", "replace")
    out = []
    for _ in range(n):
        key, count = u32(b, p), b[p + 4]
        kinds = [(b[p + 5 + i // 4] >> (i % 4 * 2)) & 3 for i in range(count)]
        p = (p + 5 + (count + 3) // 4 + 3) & ~3
        vals = []
        for k in kinds:
            raw = u32(b, p)
            if k == 0:
                vals.append(strs[raw:strs.index(b"\0", raw)].decode("utf-8", "replace") if raw < len(strs) else None)
            else:
                vals.append(raw if k == 1 else round(struct.unpack_from("<f", b, p)[0], 6))
            p += 4
        out.append((ROW_NAMES.get(key, f"0x{key:08x}"), vals, kinds))
    return out


def xpck(b):
    """[(nom, données)] d'une archive XPCK (.pck, .xa) ; vide si ce n'en est pas une."""
    if b[:4] != b"XPCK":
        return []
    count = struct.unpack_from("<H", b, 4)[0] & 0xFFF
    info, names_off, data, _, names_size = (x * 4 for x in struct.unpack_from("<5H", b, 6))
    names, out = decompress(b[names_off:names_off + names_size]), []
    for i in range(count):
        _, noff, olo, slo, ohi, shi = struct.unpack_from("<IHHHBB", b, info + i * 12)
        at = data + (olo | ohi << 16) * 4
        out.append((names[noff:names.index(b"\0", noff)].decode("ascii", "replace"), b[at:at + (slo | shi << 16)]))
    return sorted(out)


# --- affichage ------------------------------------------------------------------------------------------
def show_value(row, i, v, kind, ids):
    if kind == 0:
        return "null" if v is None else f'"{v}"'
    if kind == 2:
        return f"{v:g}"
    name = COLUMNS.get(row, {}).get(i, (None, None, {}, None))[2].get(v)
    if name:
        return name
    if v > 9999 and v in ids:
        return ids[v]
    signed = v - (1 << 32) if v >= 1 << 31 else v
    return str(signed) if abs(signed) < 1 << 24 else f"0x{v:08x}"


def show_row(row, vals, kinds, ids, long=False):
    cols = COLUMNS.get(row, {})
    parts = []
    for i, (v, k) in enumerate(zip(vals, kinds)):
        name, probable, _, about = cols.get(i, (None, False, {}, ""))
        label = f"{name}{'?' if probable else ''}" if name else str(i)
        if long:
            parts.append(f"  {i:>3} {name or '-':<22} {show_value(row, i, v, k, ids):<34} {about}".rstrip()
                         + (" (probable)" if probable else ""))
        else:
            parts.append(f"{label}={show_value(row, i, v, k, ids)}")
    return "\n".join(parts) if long else f"{row}  " + "  ".join(parts)


def column_index(row, key):
    if key.isdigit():
        return int(key)
    for i, (name, *_) in COLUMNS.get(row, {}).items():
        if normalize(name) == normalize(key):
            return i
    sys.exit(f"colonne « {key} » inconnue dans {row} (noms : {', '.join(c[0] for c in COLUMNS.get(row, {}).values()) or 'aucun'})")


def parts_of(game, path, inner):
    """[(nom affiché, données)] : le fichier, ou ceux de l'archive qui correspondent à `inner`."""
    b = game.read(path)
    files = xpck(b)
    if not files:
        return [(path, b)] if not inner else []
    return [(f"{path} | {n}", d) for n, d in files if n.endswith(".cfg.bin") and fnmatch.fnmatchcase(n, inner or "*")]


# --- commandes ------------------------------------------------------------------------------------------
def cmd_tables(_, __):
    for name, path in TABLES.items():
        print(f"{name:<22} {path}")


def cmd_colonnes(a, _):
    if not a.args:
        return print("\n".join(sorted(COLUMNS)))
    row = a.args[0].upper()
    if row not in COLUMNS:
        sys.exit(f"{row} : pas de noms de colonnes (utilise les numéros)")
    for i, (name, probable, values, about) in sorted(COLUMNS[row].items()):
        print(f"{i:>3} {name + ('?' if probable else ''):<24} {about}")
        if values:
            print(f"    {'':<24} valeurs : " + ", ".join(f"{v} ({n})" for n, v in values.items()))


def cmd_chercher(a, game):
    wanted = normalize(" ".join(a.args))
    hits = [c for c in game.names() if wanted in normalize(c[1])]
    for kind, name, ident, nth, table, row, _ in hits:
        ref = f"{kind}:{name}" + (f"#{nth}" if nth else "")
        print(f"0x{ident:08x}  {ref:<44} {table} / {row}")
    print(f"{len(hits)} fiche(s)")


def cmd_fiche(a, game):
    ident = game.ident(a.args[0])
    ids = game.by_id()
    kind = a.args[0].split(":")[0]
    hits = [c for c in game.names() if c[2] == ident and (c[0] == kind or kind not in {k[0] for k in game.KINDS})]
    if not hits:
        sys.exit(f"« {a.args[0]} » : aucune fiche")
    for k, name, _, _, table, row, vals in hits:
        kinds = next(t for p in game.table(table) for r, v, t in cfg_rows(game.read(p)) if r == row and v == vals)
        print(f'{k}:{name}   "table": "{table}", "row": "{row}"   0x{ident:08x}')
        print(show_row(row, vals, kinds, ids, long=True))


def cmd_lignes(a, game):
    where = []
    for w in a.ou or []:
        col, _, want = w.partition("=")
        where.append((col, game.ident(want) if ":" in want or want.startswith("0x") else None, normalize(want)))
    ids, shown, total = game.by_id(), 0, 0
    row_wanted = a.args[1] if len(a.args) > 1 else None
    for path in game.table(a.args[0]):
        for name, data in parts_of(game, path, a.dans):
            counts, printed = {}, False
            for row, vals, kinds in cfg_rows(data):
                counts[row] = counts.get(row, -1) + 1
                if row_wanted and row != row_wanted:
                    continue
                ok = True
                for col, number, text in where:
                    i = column_index(row, col)
                    ok &= i < len(vals) and (vals[i] == number if number is not None
                                             else normalize(show_value(row, i, vals[i], kinds[i], ids)) == text)
                if not ok:
                    continue
                total += 1
                if shown >= a.max:
                    continue
                if not printed:
                    print(f"--- {name}")
                    printed = True
                shown += 1
                print(f'"nth" {counts[row]:<4} {show_row(row, vals, kinds, ids)}')
    print(f"{total} ligne(s)" + (f", {shown} montrées (--max pour en voir plus)" if total > shown else ""))


def cmd_utilise(a, game):
    ids, total, wanted = game.by_id(), 0, {game.ident(a.args[0])}
    for n in game.names():  # un Yo-kai a deux fiches : yokai: (combats) et base: (cachettes, conditions)
        if n[0] == "yokai" and n[2] in wanted:
            wanted.add(n[6][1])
    paths = [p for t in TABLES for p in game.table(t)] + game.glob("data/res/map/*/*.pck")
    for path in dict.fromkeys(paths):
        for name, data in parts_of(game, path, "*.cfg.bin" if path.endswith(".pck") else None):
            for row, vals, kinds in cfg_rows(data):
                if any(v in wanted and k == 1 for v, k in zip(vals, kinds)):
                    total += 1
                    if total <= a.max:
                        print(f"{name}\n    {show_row(row, vals, kinds, ids)[:400]}")
    print(f"{total} ligne(s)")


def cmd_fichiers(a, game):
    found = game.glob(a.args[0] if "*" in a.args[0] else a.args[0].rstrip("/") + "*")
    print("\n".join(found[:a.max]) + f"\n{len(found)} fichier(s)")


def cmd_icones(_, game):
    used = {}
    for path in game.table("objets"):
        for row, v, _ in cfg_rows(game.read(path)):
            if len(v) > 14:
                used[(v[12], v[13])] = v
    free = [(x, y) for y in range(32) for x in range(32)
            if (x, y) not in used and f"data/menu/item_icon/item_{y * 32 + x + 1:04d}.xi" in game.files]
    for x, y in free:
        print(f'"icon": [{x}, {y}]   item_{y * 32 + x + 1:04d}.xi')
    print(f"{len(free)} case(s) libre(s), avec leur grande image")


def cmd_image(a, game):
    path, _, inner = a.args[0].partition("|")
    data = game.read(path)
    if inner:
        data = dict(xpck(data))[inner]
    w, h, px = imgc(data)
    out = Path(a.args[1] if len(a.args) > 1 else Path(inner or path).stem + ".png")
    save_png(out, w, h, px)
    print(f"{out} ({w}x{h}) : image du jeu, à ne pas distribuer")


# --- images (l'inverse de common/src/assets/l5_encode.cpp) ------------------------------------------------
ETC_MOD = [(2, 8), (5, 17), (9, 29), (13, 42), (18, 60), (24, 80), (33, 106), (47, 183)]


def etc1_block(v):
    hi, lo = v >> 32, v & 0xFFFFFFFF
    flip, t = hi & 1, ((hi >> 5) & 7, (hi >> 2) & 7)
    c = [[], []]
    for at in (24, 16, 8):
        byte = (hi >> at) & 0xFF
        if hi & 2:
            a, d = byte >> 3, byte & 7
            b = (a + (d - 8 if d & 4 else d)) & 31
            c[0].append(a << 3 | a >> 2), c[1].append(b << 3 | b >> 2)
        else:
            c[0].append((byte >> 4) * 17), c[1].append((byte & 15) * 17)
    out = []
    for i in range(16):
        sub = (i % 4 if flip else i // 4) >= 2
        d = ETC_MOD[t[sub]][(lo >> i) & 1] * (-1 if (lo >> (16 + i)) & 1 else 1)
        out.append(tuple(max(0, min(255, k + d)) for k in c[sub]))
    return out


def read_pixel(fmt, p):
    v = p[0] | (p[1] << 8 if len(p) > 1 else 0)
    n5, n6 = (lambda x: (x & 31) * 255 // 31), (lambda x: (x & 63) * 255 // 63)
    if fmt == 0x00:
        return p[3], p[2], p[1], p[0]
    if fmt == 0x03:
        return p[2], p[1], p[0], 255
    if fmt == 0x01:
        return tuple(((v >> s) & 15) * 17 for s in (12, 8, 4, 0))
    if fmt == 0x04:
        return n5(v >> 11), n6(v >> 5), n5(v), 255
    if fmt == 0x0A:
        return (v >> 8,) * 3 + (v & 255,)
    if fmt == 0x0B:
        return ((v >> 4) * 17,) * 3 + ((v & 15) * 17,)
    sys.exit(f"format d'image 0x{fmt:02x} non géré")


PIXEL_BYTES = {0x00: 4, 0x03: 3, 0x01: 2, 0x04: 2, 0x0A: 2, 0x0B: 1}


def imgc(b):
    """(largeur, hauteur, octets RGBA) d'une image .xi."""
    if b[:4] != b"IMGC":
        sys.exit("ce n'est pas une image .xi")
    fmt, tile_bytes, w, h = b[10], *struct.unpack_from("<3H", b, 14)
    at, tsize, dsize = u32(b, 0x1C), u32(b, 0x38), u32(b, 0x3C)
    table, data = decompress(b[at:at + tsize]), decompress(b[at + tsize:at + tsize + dsize])
    wide = struct.unpack_from("<H", table)[0] == 0x453
    idx = struct.unpack_from(f"<{(len(table) - 8) // 4}I", table, 8) if wide else struct.unpack(f"<{len(table) // 2}H", table)
    px = bytearray(w * h * 4)

    def put(x, y, c):
        if y < h:
            px[(y * w + x) * 4:(y * w + x) * 4 + 4] = bytes(c)

    for t, ti in enumerate(idx[:w // 8 * ((h + 7) // 8)]):
        if ti in (0xFFFF, 0xFFFFFFFF):
            continue
        tx, ty, tile = t % (w // 8) * 8, t // (w // 8) * 8, data[ti * tile_bytes:(ti + 1) * tile_bytes]
        if fmt in PIXEL_BYTES:
            n = PIXEL_BYTES[fmt]
            for i in range(64):
                put(tx + ((i >> 1 & 1) | (i >> 2 & 2) | (i >> 3 & 4)), ty + ((i & 1) | (i >> 1 & 2) | (i >> 2 & 4)),
                    read_pixel(fmt, tile[i * n:i * n + n]))
        elif fmt in (0x1B, 0x1C):
            n = 16 if fmt == 0x1C else 8
            for k, (bx, by) in enumerate(((0, 0), (0, 4), (4, 0), (4, 4))):
                blk = tile[k * n:k * n + n]
                alpha = struct.unpack_from("<Q", blk)[0] if n == 16 else (1 << 64) - 1
                for i, c in enumerate(etc1_block(struct.unpack_from("<Q", blk, n - 8)[0])):
                    put(tx + bx + i % 4, ty + by + i // 4, (*c, ((alpha >> (4 * i)) & 15) * 17))
        else:
            sys.exit(f"format d'image 0x{fmt:02x} non géré")
    return w, h, bytes(px)


def save_png(path, w, h, px):
    raw = b"".join(b"\0" + px[y * w * 4:(y + 1) * w * 4] for y in range(h))
    chunk = lambda t, d: struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d) & 0xFFFFFFFF)
    Path(path).write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0))
                           + chunk(b"IDAT", zlib.compress(raw)) + chunk(b"IEND", b""))


COMMANDS = {"tables": (cmd_tables, 0), "colonnes": (cmd_colonnes, 0), "chercher": (cmd_chercher, 1), "fiche": (cmd_fiche, 1),
            "lignes": (cmd_lignes, 1), "utilise": (cmd_utilise, 1), "fichiers": (cmd_fichiers, 1),
            "icones": (cmd_icones, 0), "image": (cmd_image, 1)}


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("commande", choices=COMMANDS)
    p.add_argument("args", nargs="*")
    p.add_argument("--rom", help="fichier .3ds (sinon celui de Data\\LastGame.txt)")
    p.add_argument("--jeu", default=str(GAME_DIR), help="dossier du jeu (contient Data\\LastGame.txt)")
    p.add_argument("--dans", help="fichier dans l'archive .pck, « * » accepté")
    p.add_argument("--ou", action="append", metavar="colonne=valeur", help="filtre, répétable")
    p.add_argument("--max", type=int, default=40, help="nombre de lignes montrées (40)")
    a = p.parse_args()
    fn, needed = COMMANDS[a.commande]
    if len(a.args) < needed:
        sys.exit(f"« {a.commande} » demande un nom ou un chemin ; voir python tables.py --help")
    game = None
    if a.commande not in ("tables", "colonnes"):
        rom = a.rom
        if not rom:
            last = Path(a.jeu) / "Data" / "LastGame.txt"
            if not last.exists():
                sys.exit(f"{last} introuvable : donne la ROM avec --rom, ou le dossier du jeu avec --jeu")
            rom = last.read_text(encoding="utf-8-sig").splitlines()[0].strip()
        game = Game(rom)
    fn(a, game)


if __name__ == "__main__":
    main()
