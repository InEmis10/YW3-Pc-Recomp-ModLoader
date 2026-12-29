"""Génère sdk/include/yw3_spawns.h : les points d'arrivée sur les cartes utilisés par les scripts du jeu.

    python data/scripts/gen_spawns.py [DOSSIER]

DOSSIER : scripts .xq décompilés par XtractQuery (défaut data/scripts/xq_cache, voir dump_scripts.py).
Les événements changent de carte avec reserve_jump_map("t501i01", x, y, z, angle, ...) (ou
reserve_jump_map2) : chaque appel dont la carte et la position sont écrites en clair donne un
point, nommé d'après le script et la fonction qui l'utilisent. (0, 0, 0) = entrée par défaut de la
carte : ignoré. Pour api->warp_to(point.map, point.x, point.y, point.z, point.angle).
"""
import re
import sys
import zlib
from pathlib import Path

DST = Path(__file__).resolve().parents[2] / "sdk" / "include" / "yw3_spawns.h"
DEFAULT_DIR = Path(__file__).resolve().parent / "xq_cache"
NUM = r"(-?\d+(?:\.\d+)?)f?"
CALL = re.compile(rf'reserve_jump_map2?\(\s*"([te]\d{{3}}[a-z]\d{{2,3}})"\s*,\s*{NUM}\s*,\s*{NUM}\s*,\s*{NUM}\s*,\s*{NUM}')
FUNC = re.compile(r"^(\w+)\([^)]*\)\s*$")


def fl(v):
    """flottant C valide : 12 -> 12.0f, -45.5 -> -45.5f"""
    t = f"{v:g}"
    return (t if any(c in t for c in ".e") else t + ".0") + "f"


def main():
    folder = Path(sys.argv[1]) if len(sys.argv) > 1 else DEFAULT_DIR
    files = sorted(folder.glob("*.txt"))
    if not files:
        sys.exit(f"aucun script décompilé dans {folder} : lance d'abord data/scripts/dump_scripts.py")
    points, seen = [], set()
    for f in files:
        script = re.sub(r"\.xq\.txt$", "", f.name).split("__")[-1]
        func = "?"
        for line in f.read_text(encoding="utf-8", errors="replace").splitlines():
            m = FUNC.match(line)
            if m:
                func = m.group(1)
                continue
            for m in CALL.finditer(line):
                mp = m.group(1)
                x, y, z, a = (float(v) for v in m.group(2, 3, 4, 5))
                key = (mp, round(x), round(y), round(z))
                if (x, y, z) == (0, 0, 0) or key in seen:
                    continue
                seen.add(key)
                points.append((mp, x, y, z, a, f"{script} : {func}"))
    points.sort(key=lambda p: (p[0], p[5]))
    lines = [
        "// Généré par data/scripts/gen_spawns.py depuis les scripts du jeu : ne pas modifier à la main.",
        "//",
        "// Points d'arrivée utilisés par les événements (reserve_jump_map des scripts), par carte :",
        "//   api->warp_to(p->map, p->x, p->y, p->z, p->angle);",
        "// Nom = script et fonction qui l'utilisent. Définir YW3_SPAWNS_TABLE avant d'inclure yw3mod.h.",
        f"// {len(points)} points sur {len({p[0] for p in points})} cartes.",
        "#ifndef YW3_SPAWNS_H",
        "#define YW3_SPAWNS_H",
        "",
        "#ifdef YW3_SPAWNS_TABLE",
        "typedef struct Yw3SpawnInfo {",
        "    unsigned map;     /* YW3_MAP_... */",
        "    float x, y, z, angle;",
        "    const char *name; /* « ev50_6100 : Main » */",
        "} Yw3SpawnInfo;",
        "static const Yw3SpawnInfo yw3_spawn_table[] = {",
    ]
    for mp, x, y, z, a, name in points:
        lines.append(f'    {{0x{zlib.crc32(mp.encode()):08x}u, {fl(x)}, {fl(y)}, {fl(z)}, {fl(a)}, "{mp} {name}"}},')
    lines += [
        "};",
        f"#define YW3_SPAWN_TABLE_COUNT {len(points)}",
        "#endif // YW3_SPAWNS_TABLE",
        "",
        "#endif // YW3_SPAWNS_H",
        "",
    ]
    DST.write_text("\n".join(lines), encoding="utf-8")
    print(f"yw3_spawns.h : {len(points)} points sur {len({p[0] for p in points})} cartes")


if __name__ == "__main__":
    main()
