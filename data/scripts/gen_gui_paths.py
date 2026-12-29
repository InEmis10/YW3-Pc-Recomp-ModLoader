"""Génère sdk/include/yw3_gui_paths.h : les chemins des interfaces du jeu dans la ROM.

Lit la ROM (lecture seule) et liste tout ce qui est sous data/menu/ dans yw_a.fa et dans l'archive
de langue (yw_lg_fr.fa...) :
  - chaque archive .xa  -> une macro avec son chemin ;
  - chaque image .xi qu'elle contient -> une macro "archive, image", avec sa taille et son format ;
  - chaque image .xi rangée seule -> une macro avec son chemin.
Seuls les NOMS sont écrits : aucune image n'est extraite.

    python data/scripts/gen_gui_paths.py [rom.3ds] [sortie.h]

Sans arguments : la ROM de Data\\LastGame.txt du jeu -> sdk/include/yw3_gui_paths.h du projet.
"""
import re
import struct
import sys
import zlib
from pathlib import Path

GAME_DIR = Path.home() / "Desktop" / "YKW3-PC-Builder"
DEFAULT_DST = Path(__file__).resolve().parents[2] / "sdk" / "include" / "yw3_gui_paths.h"
PREFIX = "data/menu/"

u16 = lambda b, o: struct.unpack_from("<H", b, o)[0]
u32 = lambda b, o: struct.unpack_from("<I", b, o)[0]


# --- compression Level-5 -------------------------------------------------------------------------
def decompress(b):
    h = u32(b, 0)
    method, size, s = h & 7, h >> 3, b[4:]
    if method == 0:
        return s[:size]
    if method == 1:
        out, i = bytearray(), 0
        while len(out) < size:
            flags = s[i]; i += 1
            for bit in range(8):
                if len(out) >= size:
                    break
                if flags & (0x80 >> bit):
                    b1, b2 = s[i], s[i + 1]; i += 2
                    n, disp = (b1 >> 4) + 3, ((b1 & 0xF) << 8 | b2) + 1
                    for _ in range(n):
                        out.append(out[-disp])
                else:
                    out.append(s[i]); i += 1
        return bytes(out)
    if method in (2, 3):
        bits = 4 if method == 2 else 8
        tree_size = (s[0] + 1) * 2
        out, i, pos, val, nb = bytearray(), tree_size, 1, 0, 0
        while len(out) < size:
            word = u32(s, i); i += 4
            for k in range(31, -1, -1):
                node = s[pos]
                nxt = (pos & ~1) + (node & 0x3F) * 2 + 2
                if (word >> k) & 1:
                    leaf, pos = node & 0x40, nxt + 1
                else:
                    leaf, pos = node & 0x80, nxt
                if leaf:
                    v = s[pos]; pos = 1
                    if bits == 8:
                        out.append(v)
                    else:
                        val |= v << (4 * nb); nb += 1
                        if nb == 2:
                            out.append(val); val = 0; nb = 0
                    if len(out) >= size:
                        break
        return bytes(out)
    if method == 4:
        out, i = bytearray(), 0
        while len(out) < size:
            f = s[i]; i += 1
            if f & 0x80:
                out += bytes([s[i]]) * ((f & 0x7F) + 3); i += 1
            else:
                out += s[i:i + f + 1]; i += f + 1
        return bytes(out[:size])
    if method == 5:
        return zlib.decompress(s)[:size]
    raise ValueError(f"compression {method}")


# --- .3ds -> RomFS -> archives ARC0 ----------------------------------------------------------------
class Rom:
    def __init__(self, path):
        self.f = open(path, "rb")
        h = self.read(0, 0x200)
        assert h[0x100:0x104] == b"NCSD", "pas une ROM .3ds"
        ncch = u32(h, 0x120) * 0x200
        n = self.read(ncch, 0x200)
        assert n[0x18F] & 0x04, "ROM chiffrée"
        romfs = ncch + u32(n, 0x1B0) * 0x200
        iv = self.read(romfs, 0x60)
        bs = 1 << u32(iv, 0x4C)
        l3 = romfs + ((0x60 + u32(iv, 0x08) + bs - 1) // bs) * bs
        _, _, _, dmo, dms, _, _, fmo, fms, fdo = struct.unpack_from("<10I", self.read(l3, 0x28))
        self.dmeta, self.fmeta, self.fdata = self.read(l3 + dmo, dms), self.read(l3 + fmo, fms), l3 + fdo

    def read(self, off, n):
        self.f.seek(off)
        return self.f.read(n)

    def root_files(self):
        out, f = {}, u32(self.dmeta, 0x0C)
        while f != 0xFFFFFFFF:
            nl = u32(self.fmeta, f + 0x1C)
            name = self.fmeta[f + 0x20:f + 0x20 + nl].decode("utf-16le")
            out[name] = self.fdata + struct.unpack_from("<Q", self.fmeta, f + 8)[0]
            f = u32(self.fmeta, f + 4)
        return out


def arc0_files(rom, base, prefix):
    h = rom.read(base, 0x48)
    assert h[:4] == b"ARC0"
    d_off, h_off, f_off, n_off, data = struct.unpack_from("<5i", h, 4)
    tab = lambda a, b: decompress(rom.read(base + a, b - a))
    dirs, files, names = tab(d_off, h_off), tab(f_off, n_off), tab(n_off, data)
    cstr = lambda o: names[o:names.index(b"\0", o)].decode("ascii", "replace")
    for d in range(u16(h, 0x18)):
        _, _, _, first, count, fname, dname = struct.unpack_from("<IHHHHII", dirs, d * 20)
        dn = cstr(dname)
        if not (dn.startswith(prefix) or prefix.startswith(dn)):
            continue
        for k in range(count):
            _, fn, off, size = struct.unpack_from("<4I", files, (first + k) * 16)
            path = dn + cstr(fname + fn)
            if path.startswith(prefix):
                yield path, base + data + off, size


FORMATS = {0x00: "RGBA8888", 0x01: "RGBA4444", 0x02: "RGBA5551 police", 0x03: "RGB888", 0x04: "RGB565",
           0x0A: "LA88", 0x0B: "LA44", 0x1B: "ETC1", 0x1C: "ETC1A4"}


def xi_info(head):
    """Taille et format d'une image IMGC, d'après son en-tête."""
    if head[:4] != b"IMGC":
        return None
    fmt = head[0x0A]
    return u16(head, 0x10), u16(head, 0x12), FORMATS.get(fmt, f"format 0x{fmt:02X}, inconnu")


def xa_images(rom, off, size):
    """[(nom, (w, h, format))] des images d'une archive XPCK, sans lire les données."""
    h = rom.read(off, 0x14)
    if h[:4] != b"XPCK":
        return []
    count = h[4] | (h[5] & 0xF) << 8
    info, names, data, _, names_size = [u16(h, 6 + 2 * i) * 4 for i in range(5)]
    head = rom.read(off, max(info + count * 12, names + names_size))
    nt = decompress(head[names:names + names_size])
    out = []
    for i in range(count):
        _, noff, olo, _, ohi, _ = struct.unpack_from("<IHHHBB", head, info + i * 12)
        name = nt[noff:nt.index(b"\0", noff)].decode("ascii", "replace")
        if name.endswith(".xi"):
            out.append((name, xi_info(rom.read(off + data + ((ohi << 16) | olo) * 4, 0x14))))
    return sorted(out)


# --- en-tête C ----------------------------------------------------------------------------------
def macro(path):
    s = path[len(PREFIX):]
    s = re.sub(r"\.(xa|xi)$", "", s)
    return "YW3_GUI_" + re.sub(r"[^A-Za-z0-9]+", "_", s).strip("_").upper()


# Fonds et éléments repérés à l'œil dans la conversation (noms donnés par nous, pas par le jeu).
CURATED = [
    ("Écran titre", [
        ("TITLE_PILLS", "TITLE_D00_A_000", "pilules bleue (377,130,54,36) et orange (321,130,54,36), titre japonais"),
        ("TITLE_TEXT_FR", "TITLE_D00_C_FR_000", "« Nouvelle partie », « Continuer » en image, pilules, fond"),
    ]),
    ("Boutique (shop_u00) : fond utilisé par la fenêtre « Mods »", [
        ("SHOP_CIRCLES", "SHOP_U00_000", "cercles blancs très transparents, à répéter"),
        ("SHOP_DOTS", "SHOP_U00_001", "points blancs très transparents, à répéter"),
        ("SHOP_GRADIENT", "SHOP_U00_002", "dégradé vert, à étirer"),
        ("SHOP_HEADER", "SHOP_U00_003", "bandeau du haut : courbe noire + bande verte"),
    ]),
    ("Boutique (shop_d00, écran du bas)", [
        ("SHOP_D_GRADIENT", "SHOP_D00_000", "dégradé vert / jaune"),
        ("SHOP_D_CIRCLES", "SHOP_D00_001", "cercles transparents"),
        ("SHOP_D_DOTS", "SHOP_D00_002", "points transparents"),
        ("SHOP_D_HEADER", "SHOP_D00_004", "petit bandeau vert"),
    ]),
    ("Sauvegarde (mm_save_bg)", [
        ("SAVE_D_GRADIENT", "MM_SAVE_BG_D00_000", "dégradé crème / bleu"),
        ("SAVE_D_STARS", "MM_SAVE_BG_D00_001", "étoiles et points colorés"),
        ("SAVE_D_HEADER", "MM_SAVE_BG_D00_003", "petit bandeau rouge"),
        ("SAVE_U_STARS", "MM_SAVE_BG_U00_000", "étoiles et points colorés"),
        ("SAVE_U_GRADIENT", "MM_SAVE_BG_U00_002", "dégradé orange"),
        ("SAVE_U_HEADER", "MM_SAVE_BG_U00_003", "bandeau rouge et bleu"),
    ]),
    ("Menu principal (mm_cmn, variantes _00 à _10)", [
        ("MAIN_D_GRADIENT", "MM_CMN_DS00_00_000", "dégradé ciel bleu"),
        ("MAIN_D_CIRCLES", "MM_CMN_DS00_00_001", "cercles transparents"),
        ("MAIN_D_DOTS", "MM_CMN_DS00_00_002", "points transparents"),
        ("MAIN_D_HEADER", "MM_CMN_DS00_00_003", "bandeau noir + bande bleue"),
        ("MAIN_U_DOTS", "MM_CMN_US00_00_001", "points transparents"),
        ("MAIN_U_GRADIENT", "MM_CMN_US00_00_002", "dégradé violet / bleu"),
        ("MAIN_U_HEADER", "MM_CMN_US00_00_003", "bandeau noir + bandes bleue et violette"),
        ("MAIN_WORDS", "MM_CMN_D00_006", "mots du menu (japonais) et pilules colorées"),
    ]),
    ("Fenêtres et listes", [
        ("WIN_STARS_BLUE", "WIN_005", "étoiles bleu clair"),
        ("WIN_STARS_PURPLE", "WIN_006", "étoiles violettes"),
        ("WIN_PARTS", "WIN_007", "morceaux de fenêtres, bulles, bandeaux"),
        ("WIN_BUTTONS", "WIN_008", "boutons et icônes divers"),
        ("LIST_ICONS", "LIST_CMN_D00_002", "icônes, pilule orange, pilule grise"),
        ("SAVE_PILLS", "MM_SAVE_D00_002", "pilules orange / bleue, avatars"),
    ]),
]


def main():
    rom_path = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(
        (GAME_DIR / "Data" / "LastGame.txt").read_text(encoding="utf-8").splitlines()[0].strip())
    dst = Path(sys.argv[2]) if len(sys.argv) > 2 else DEFAULT_DST
    rom = Rom(rom_path)
    root = rom.root_files()
    archives = ["yw_a.fa"] + sorted(n for n in root if n.startswith("yw_lg_") and n.endswith(".fa"))

    entries = {}  # chemin -> (archive .fa, images ou info)
    for fa in archives:
        print("lecture de", fa, "...", flush=True)
        for path, off, size in arc0_files(rom, root[fa], PREFIX):
            if path in entries:
                continue
            if path.endswith(".xa"):
                entries[path] = (fa, xa_images(rom, off, size))
            elif path.endswith(".xi"):
                entries[path] = (fa, xi_info(rom.read(off, 0x14)))

    used, names = set(), {}
    for path in sorted(entries):
        m = macro(path) + ("_XI" if path.endswith(".xi") else "")
        while m in used:
            m += "_"
        used.add(m)
        names[path] = m

    lines = [
        "// Généré par data/scripts/gen_gui_paths.py depuis la ROM du jeu : ne pas modifier à la main.",
        "//",
        "// Chemins des interfaces du jeu (data/menu/), pour les lire dans la ROM pendant le jeu :",
        "//   rom_image(YW3_GUI_SHOP_U00_002, img);       // archive .xa + image .xi",
        "//   rom_file(YW3_GUI_SHOP_U00, bytes);          // l'archive entière",
        "// Seuls les noms sont ici : aucune image du jeu n'est copiée dans le projet.",
        "// Les archives *_fr sont dans yw_lg_fr.fa, les autres dans yw_a.fa (rom_file cherche dans les deux).",
        "#ifndef YW3_GUI_PATHS_H",
        "#define YW3_GUI_PATHS_H",
        "",
        "// ==============================================================================================",
        "// Repérés à l'œil : fonds, bandeaux, motifs, boutons",
        "// ==============================================================================================",
    ]
    by_macro = {}
    for path, (fa, data) in entries.items():
        if path.endswith(".xa"):
            for img, _ in data:
                by_macro[f"{names[path]}_{re.sub(r'[^A-Za-z0-9]+', '_', img[:-3]).upper()}"] = True
    for title, items in CURATED:
        lines.append(f"\n// --- {title}")
        for alias, target, desc in items:
            if f"YW3_GUI_{target}" not in by_macro:
                print("absent de la ROM :", target)
                continue
            lines.append(f"#define YW3_BG_{alias:<18} YW3_GUI_{target:<22} // {desc}")
    lines += [
        "",
        "// Polices du jeu (format .xf) : ft_nrm est utilisée par toute l'interface (gui_font.cpp)",
        '#define YW3_FONT_NORMAL "fnt/ft_nrm.xf"',
        '#define YW3_FONT_SMALL  "fnt/ft_sml.xf"',
        "",
        "// ==============================================================================================",
        f"// Tout data/menu/ : {len(entries)} fichiers",
        "// ==============================================================================================",
    ]
    n_images = 0
    for path in sorted(entries):
        fa, data = entries[path]
        m = names[path]
        if path.endswith(".xi"):
            info = f" // {data[0]}x{data[1]} {data[2]}" if data else ""
            lines.append(f'#define {m} "{path}"{info}')
            n_images += 1
            continue
        lines.append("")
        lines.append(f'#define {m} "{path}"' + (f" // {fa}" if fa != "yw_a.fa" else ""))
        for img, info in data:
            im = f"{m}_{re.sub(r'[^A-Za-z0-9]+', '_', img[:-3]).upper()}"
            desc = f" // {info[0]}x{info[1]} {info[2]}" if info else ""
            lines.append(f'#define {im} {m}, "{img}"{desc}')
            n_images += 1
    lines += ["", "#endif // YW3_GUI_PATHS_H", ""]
    dst.write_text("\n".join(lines), encoding="utf-8")
    print(f"{dst} : {len(entries)} fichiers, {n_images} images")


if __name__ == "__main__":
    main()
