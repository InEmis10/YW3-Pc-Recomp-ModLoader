"""Génère sdk/include/yw3_maps.h : les cartes du jeu, par identifiant et par nom affiché.

Lit la ROM (lecture seule) :
  - chaque dossier data/map/<id>/ de yw_a.fa          -> YW3_MAP_<ID>        (CRC32 de l'identifiant)
  - chaque archive de langue yw_lg_<xx>.fa présente    -> YW3_MAP_<XX>_<NOM>  (même valeur)
    Les noms viennent de data/res/text/system_text_<xx>.cfg.bin : le texte dont l'identifiant est le
    CRC32 de la carte est son nom affiché (« Les Hauts de Granval » pour t101g00).
Une ROM européenne française ne contient que yw_lg_fr.fa : pour les noms anglais, passer en plus une
ROM qui contient yw_lg_en.fa (les identifiants des cartes sont les mêmes).

    python data/scripts/gen_maps.py [rom.3ds ...] [-o sortie.h]

Sans arguments : la ROM de Data\\LastGame.txt du jeu -> sdk/include/yw3_maps.h du projet.
"""
import re
import struct
import sys
import unicodedata
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from gen_gui_paths import GAME_DIR, Rom, arc0_files, decompress  # noqa: E402

DEFAULT_DST = Path(__file__).resolve().parents[2] / "sdk" / "include" / "yw3_maps.h"
LANG_NAMES = {"FR": "français", "EN": "anglais", "DE": "allemand", "IT": "italien", "ES": "espagnol"}

u32 = lambda b, o: struct.unpack_from("<I", b, o)[0]


def cfg_rows(b):
    """Lignes (clé CRC32, [valeurs]) d'un .cfg.bin de Level-5 (chaînes décodées en UTF-8)."""
    if b[:4] not in (b"\0\0\0\0",) and u32(b, 4) > len(b):  # compressé
        b = decompress(b)
    n, so, sl = u32(b, 0), u32(b, 4), u32(b, 8)
    strs, p = b[so:so + sl], 0x10
    for _ in range(n):
        key, count = u32(b, p), b[p + 4]
        types = p + 5
        p = (types + (count + 3) // 4 + 3) & ~3
        vals = []
        for i in range(count):
            t, raw = (b[types + i // 4] >> ((i % 4) * 2)) & 3, u32(b, p)
            p += 4
            if t == 0:
                vals.append(strs[raw:strs.index(b"\0", raw)].decode("utf-8", "replace") if raw < len(strs) else None)
            elif t == 1:
                vals.append(struct.unpack("<i", struct.pack("<I", raw))[0])
            else:
                vals.append(raw)
        yield key, vals


def macro_name(text):
    text = re.sub(r"<[^>]*>", "", text)  # balises de couleur <CN>...</C>
    text = unicodedata.normalize("NFKD", text).encode("ascii", "ignore").decode()
    return re.sub(r"[^A-Za-z0-9]+", "_", text).strip("_").upper()


def main():
    args, dst = [], DEFAULT_DST
    it = iter(sys.argv[1:])
    for a in it:
        if a == "-o":
            dst = Path(next(it))
        else:
            args.append(Path(a))
    if not args:
        args = [Path((GAME_DIR / "Data" / "LastGame.txt").read_text(encoding="utf-8").splitlines()[0].strip())]

    maps = set()        # identifiants des cartes (noms de dossiers)
    names = {}          # langue -> {crc: nom affiché}
    for rom_path in args:
        print("lecture de", rom_path, flush=True)
        rom = Rom(rom_path)
        root = rom.root_files()
        for path, _, _ in arc0_files(rom, root["yw_a.fa"], "data/map/"):
            parts = path.split("/")
            if len(parts) > 3 and re.fullmatch(r"[a-z]\d{3}[a-z]\d+", parts[2]):
                maps.add(parts[2])
        for fa in sorted(n for n in root if re.fullmatch(r"yw_lg_[a-z]+\.fa", n)):
            lang = fa[6:-3].upper()
            if lang in names:
                continue
            text = f"data/res/text/system_text_{lang.lower()}.cfg.bin"
            for path, off, size in arc0_files(rom, root[fa], "data/res/text/"):
                if path == text:
                    table = {}
                    for key, vals in cfg_rows(rom.read(off, size)):
                        if len(vals) >= 3 and isinstance(vals[0], int) and isinstance(vals[2], str):
                            table.setdefault(vals[0] & 0xFFFFFFFF, vals[2])
                    names[lang] = table
                    print(f"  {fa} : {len(table)} textes", flush=True)

    crc = {m: zlib.crc32(m.encode()) for m in maps}
    langs = sorted(names, key=lambda l: (l != "FR", l != "EN", l))
    lines = [
        "// Généré par data/scripts/gen_maps.py depuis la ROM du jeu : ne pas modifier à la main.",
        "//",
        "// Cartes du jeu : valeur = CRC32 de l'identifiant (ce que renvoient api->map_id() et",
        "// api->event_value() sur YW3_EVENT_MAP_CHANGED, et ce qu'attend api->map_name()).",
        "//   if (api->map_id() == YW3_MAP_FR_LES_HAUTS_DE_GRANVAL) ...",
        "//   api->map_name(YW3_MAP_T101G00)  ->  \"t101g00\"",
        "// Noms affichés : " + (", ".join(f"{l} ({LANG_NAMES.get(l, l.lower())})" for l in langs) or "aucun")
        + ". Seules les langues présentes dans la ROM lue sont là.",
        "// Plusieurs cartes ont le même nom affiché (étages, intérieurs) : leur macro finit alors par",
        "// l'identifiant, ex. YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_101_T103I60.",
        "#ifndef YW3_MAPS_H",
        "#define YW3_MAPS_H",
        "",
        "// ==============================================================================================",
        f"// Par identifiant : {len(maps)} cartes (dossiers data/map/ de la ROM)",
        "// ==============================================================================================",
    ]
    for m in sorted(maps):
        label = next((names[l][crc[m]] for l in langs if crc[m] in names[l]), "")
        label = re.sub(r"<[^>]*>", "", label)
        lines.append(f"#define YW3_MAP_{m.upper():<10} 0x{crc[m]:08x}u" + (f" // {label}" if label else ""))

    for lang in langs:
        table = names[lang]
        named = sorted((m for m in maps if crc[m] in table and macro_name(table[crc[m]])),
                       key=lambda m: (macro_name(table[crc[m]]), m))
        counts = {}
        for m in named:
            counts[macro_name(table[crc[m]])] = counts.get(macro_name(table[crc[m]]), 0) + 1
        lines += [
            "",
            "// ==============================================================================================",
            f"// Noms {LANG_NAMES.get(lang, lang.lower())} : {len(named)} cartes nommées sur {len(maps)}",
            "// ==============================================================================================",
        ]
        for m in named:
            base = macro_name(table[crc[m]])
            name = f"YW3_MAP_{lang}_{base}" + (f"_{m.upper()}" if counts[base] > 1 else "")
            lines.append(f"#define {name} YW3_MAP_{m.upper()}")
    lines += ["", "#endif // YW3_MAPS_H", ""]
    dst.write_text("\n".join(lines), encoding="utf-8")
    print(f"{dst} : {len(maps)} cartes, langues : {', '.join(langs) or 'aucune'}")


if __name__ == "__main__":
    main()
