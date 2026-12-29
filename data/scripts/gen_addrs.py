"""Génère sdk/include/yw3_addrs.h : une macro nommée par fonction connue du jeu.

Source : commandes_script.tsv (analyse), colonnes table / entree / nom / champ2 / fonction.
Les noms viennent des tables {nom, ?, fonction} du jeu lui-même.

    python data/scripts/gen_addrs.py [commandes_script.tsv] [sortie.h]

Sans arguments : l'analyse de YW3-Recomp-Modding -> sdk/include/yw3_addrs.h du projet,
quel que soit le dossier courant.
"""
import re
import sys
from pathlib import Path

DEFAULT_SRC = Path.home() / "Desktop" / "YW3-Recomp-Modding" / "analyse" / "commandes_script.tsv"
DEFAULT_DST = Path(__file__).resolve().parents[2] / "sdk" / "include" / "yw3_addrs.h"

# table du jeu -> préfixe de la macro
TABLES = {
    "009098e8": ("EVT", "conditions des scripts d'événements"),
    "0090f440": ("AI1", "conditions de l'IA de combat (table 1)"),
    "0090fab8": ("AI2", "conditions de l'IA de combat (table 2)"),
}


def snake(name: str) -> str:
    """GetActorHPRate -> GET_ACTOR_HP_RATE"""
    s = re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name)
    s = re.sub(r"(?<=[A-Z])(?=[A-Z][a-z])", "_", s)
    return s.upper()


def main(src: str, dst: str) -> None:
    rows = []
    with open(src, encoding="utf-8") as f:
        next(f)  # en-tête
        for line in f:
            table, _entry, name, _field2, fn = line.rstrip("\r\n").split("\t")
            if table not in TABLES or not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", name):
                raise SystemExit(f"ligne inattendue : {line!r}")
            rows.append((table, name, int(fn, 16)))

    seen = {}
    out = [
        "/* yw3_addrs.h : adresses ARM des fonctions du jeu, avec leur nom.",
        " * GÉNÉRÉ par data/scripts/gen_addrs.py depuis analyse/commandes_script.tsv : ne pas modifier à la main.",
        " * Tes propres noms vont dans yw3_addrs_user.h.",
        " *",
        " * Les noms sont ceux du jeu (tables {nom, ?, fonction}). Préfixes :",
    ]
    for table, (prefix, desc) in TABLES.items():
        n = sum(1 for r in rows if r[0] == table)
        out.append(f" *   YW3_{prefix}_  table 0x{table} ({n}) : {desc}")
    out += [
        " *",
        " * Usage : api->hook(YW3_EVT_GET_MONEY, my_get_money, &original_get_money);",
        " */",
        "#ifndef YW3_ADDRS_H",
        "#define YW3_ADDRS_H",
        "",
    ]
    for table, (prefix, desc) in TABLES.items():
        out.append(f"/* --- 0x{table} : {desc} --- */")
        for t, name, fn in sorted((r for r in rows if r[0] == table), key=lambda r: r[1].lower()):
            macro = f"YW3_{prefix}_{snake(name)}"
            if macro in seen:
                raise SystemExit(f"macro en double : {macro}")
            seen[macro] = fn
            out.append(f"#define {macro:<56} 0x{fn:08x}u /* {name} */")
        out.append("")
    out += ["#endif /* YW3_ADDRS_H */", ""]

    with open(dst, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(out))
    print(f"{len(seen)} macros -> {dst}")


if __name__ == "__main__":
    if len(sys.argv) > 3:
        raise SystemExit(__doc__)
    src = sys.argv[1] if len(sys.argv) > 1 else DEFAULT_SRC
    dst = sys.argv[2] if len(sys.argv) > 2 else DEFAULT_DST
    main(src, dst)
