"""Génère sdk/include/yw3_items.h et sdk/include/yw3_yokai.h : objets et Yo-kai du jeu, par nom.

Lit la ROM (lecture seule) :
  - data/res/item/item_config_*.cfg.bin       : ITEM_CONSUME, ITEM_EQUIPMENT... = [id, nom, ...]
  - data/res/character/chara_param_*.cfg.bin  : CHARA_PARAM_INFO = [id, base, ...]
  - data/res/character/chara_base_*.cfg.bin   : CHARA_BASE_YOKAI_INFO = [base, ?, ?, ?, nom, ...]
  - data/res/text/item_text_<xx>.cfg.bin, chara_text_<xx>.cfg.bin (yw_lg_<xx>.fa) :
    NOUN_INFO = [nom, 0, ..., texte (6e valeur)]

    python data/scripts/gen_ids.py [rom.3ds ...]

Sans arguments : la ROM de Data\\LastGame.txt du jeu. Écrit dans sdk/include du projet.
Les valeurs sont des identifiants (CRC32), aucune donnée du jeu n'est copiée.
"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from gen_gui_paths import GAME_DIR, Rom, arc0_files  # noqa: E402
from gen_maps import cfg_rows, macro_name  # noqa: E402

INCLUDE = Path(__file__).resolve().parents[2] / "sdk" / "include"
U = lambda x: x & 0xFFFFFFFF

NOUN_INFO = 0x2240EA93
CHARA_PARAM_INFO = 0x4BC0A14A
CHARA_BASE_YOKAI_INFO = 0x247BF9EA
ITEM_KINDS = {  # clé de ligne -> catégorie (les autres lignes d'item_config ne sont pas des objets)
    0x59B0D543: "consommable",       # ITEM_CONSUME
    0x7B97BA9E: "équipement",        # ITEM_EQUIPMENT
    0xE2DC2279: "créature",          # ITEM_CREATURE (insectes, poissons)
    0x620E42FD: "objet important",   # ITEM_IMPORTANT
    0x403A89A3: "âme",               # ITEM_SOUL
    0xBB88E551: "autre",
    0x47B93DA7: "autre",
    0x6E10992A: "autre",
}


def find(rom, root, fa, pattern):
    for path, off, size in arc0_files(rom, root[fa], "data/res/"):
        if re.fullmatch(pattern, path):
            return list(cfg_rows(rom.read(off, size)))
    return []


def nouns(rows):
    return {U(v[0]): v[5] for k, v in rows if k == NOUN_INFO and len(v) > 5 and isinstance(v[5], str) and v[5]}


def unique(entries):
    """entries = [(nom de macro, valeur, commentaire)] : la première entrée d'un nom le garde, les
    suivantes ont le suffixe _<valeur>."""
    seen, out = set(), []
    for n, v, c in entries:
        out.append((f"{n}_{v:08X}" if n in seen else n, v, c))
        seen.add(n)
    return out


def macro(text):
    return macro_name(text.replace("œ", "oe").replace("Œ", "OE").replace("æ", "ae").replace("Æ", "AE"))


def write(path, guard, header, entries, prefix):
    lines = header + ["", f"#ifndef {guard}", f"#define {guard}", ""]
    width = max(len(prefix) + len(n) for n, _, _ in entries) + 1 if entries else 0
    for n, v, c in entries:
        lines.append(f"#define {(prefix + n).ljust(width)} 0x{v:08x}u /* {c} */")
    lines += ["", f"#endif /* {guard} */", ""]
    path.write_text("\n".join(lines), encoding="utf-8")
    print(f"{path.name} : {len(entries)} noms", flush=True)


def main():
    roms = [Path(a) for a in sys.argv[1:]] or [
        Path((GAME_DIR / "Data" / "LastGame.txt").read_text(encoding="utf-8").splitlines()[0].strip())]
    items, yokai = [], []
    for rom_path in roms:
        print("lecture de", rom_path, flush=True)
        rom = Rom(rom_path)
        root = rom.root_files()
        item_cfg = find(rom, root, "yw_a.fa", r"data/res/item/item_config_[0-9.]+\.cfg\.bin")
        param = find(rom, root, "yw_a.fa", r"data/res/character/chara_param_[0-9.]+\.cfg\.bin")
        base = find(rom, root, "yw_a.fa", r"data/res/character/chara_base_[0-9.]+\.cfg\.bin")
        base_name = {U(v[0]): U(v[4]) for k, v in base if k == CHARA_BASE_YOKAI_INFO}
        for fa in sorted(n for n in root if re.fullmatch(r"yw_lg_[a-z]+\.fa", n)):
            lang = fa[6:-3].upper()
            itext = nouns(find(rom, root, fa, rf"data/res/text/item_text_{lang.lower()}\.cfg\.bin"))
            ctext = nouns(find(rom, root, fa, rf"data/res/text/chara_text_{lang.lower()}\.cfg\.bin"))
            seen = set()
            for k, v in item_cfg:
                if k in ITEM_KINDS and len(v) > 1 and U(v[1]) in itext and U(v[0]) not in seen:
                    seen.add(U(v[0]))
                    name = itext[U(v[1])]
                    m = macro(name)
                    if m:
                        items.append((f"{lang}_{m}", U(v[0]), f"{ITEM_KINDS[k]} : {re.sub(r'<[^>]*>', '', name)}"))
            for k, v in param:
                if k != CHARA_PARAM_INFO or len(v) < 2:
                    continue
                n = base_name.get(U(v[1]))
                if n in ctext:
                    name = re.sub(r"<[^>]*>", "", ctext[n])
                    m = macro(name)
                    if m:
                        yokai.append((f"{lang}_{m}", U(v[0]), name))
            print(f"  {fa} : {len(items)} objets, {len(yokai)} Yo-kai", flush=True)

    common = [
        "// Ne pas modifier à la main : régénérer avec data/scripts/gen_ids.py (il lit la ROM du joueur).",
        "// Seuls des identifiants sont ici : les noms servent à écrire les macros, aucune donnée du jeu",
        "// n'est copiée. Plusieurs entrées ont le même nom : leur macro finit alors par l'identifiant.",
    ]
    write(INCLUDE / "yw3_items.h", "YW3_ITEMS_H", [
        "// yw3_items.h : objets du jeu (identifiant de la fiche d'item_config).",
        "//   api->item_give(YW3_ITEM_FR_RIZ_A_LA_PRUNE, 3);   api->item_count(YW3_ITEM_FR_...)",
    ] + common, unique(items), "YW3_ITEM_")
    write(INCLUDE / "yw3_yokai.h", "YW3_YOKAI_H", [
        "// yw3_yokai.h : Yo-kai et personnages du jeu (identifiant de chara_param, « paramètre »).",
        "// Un même Yo-kai peut avoir plusieurs fiches (boss, version d'histoire...) : macros en double.",
        "//   api->party_has(YW3_YOKAI_FR_JIBANYAN)",
    ] + common, unique(yokai), "YW3_YOKAI_")


if __name__ == "__main__":
    main()
