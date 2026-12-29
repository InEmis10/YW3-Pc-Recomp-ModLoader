"""Génère sdk/include/yw3_flags.h : les drapeaux d'histoire globaux que le code du jeu utilise.

Les noms des drapeaux ne sont nulle part dans le jeu (seule leur empreinte 32 bits l'est). Ce script
parcourt le code ARM (code.bin, extrait par le jeu dans Data\\Work\\<build>\\source) et relève chaque
appel aux fonctions de drapeaux (YW3_FLAG_GET / SET / BYTE_GET / BYTE_SET) dont l'identifiant est
une constante : « ldr r0, =identifiant » puis « bl fonction ».

    python data/scripts/gen_flags.py [code.bin] [--scripts DOSSIER]

Avec --scripts (dossier des scripts .xq décompilés en .txt par XtractQuery, voir dump_scripts.py),
il relève aussi les drapeaux des scripts et retrouve leurs noms quand un script les écrit en clair
(get_global_bit_flag("ev50_6100")) ou qu'ils suivent une famille connue (ev<NN>_<NNNN>, hlp_<NNNN>,
warp_<carte>...).

Chaque drapeau trouvé a une macro YW3_FLAG_ID_<HEX>. Ceux dont on a compris le rôle (en lisant le
code qui les utilise) ont en plus un nom, dans KNOWN ci-dessous : à compléter au fil des tests.
Définir YW3_FLAGS_TABLE avant d'inclure yw3mod.h donne aussi la table yw3_flag_table[] (pour une liste).
"""
import collections
import re
import struct
import sys
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from gen_gui_paths import GAME_DIR  # noqa: E402

DST = Path(__file__).resolve().parents[2] / "sdk" / "include" / "yw3_flags.h"
BASE = 0x00100000
FUNCS = {0x0013CDAC: "get", 0x0037A420: "set", 0x0013CE40: "byte_get", 0x0037A8D4: "byte_set"}

# identifiant -> (nom de macro, rôle). [lu] = déduit du code ; [vérifié] = confirmé en jeu.
KNOWN = {
    0x07596C9E: ("ARGENT_MAX_999999", "[lu] bit : plafond d'argent 999 999 au lieu de 300 000"),
    0x5EEA3531: ("PERSONNAGE_IMPOSE", "[lu] bit : le personnage joué est celui de YW3_FLAG_PERSONNAGE_CHOIX"),
    0x99EF4DEE: ("PERSONNAGE_CHOIX", "[lu] octet : personnage joué quand YW3_FLAG_PERSONNAGE_IMPOSE vaut 1"),
    0x43677DBA: ("DONNEES_JOUEUR_AUTRES", "[lu] bit : le jeu prend l'autre jeu de données du joueur (argent...)"),
    0xDF0B0383: ("EV_BRANCH_01", "[lu] octet : nom trouvé dans le code (« ev_branch_01 »), choix d'un événement"),
    0x46025239: ("EV_BRANCH_02", "[lu] octet : nom trouvé dans le code (« ev_branch_02 »)"),
    0x310562AF: ("EV_BRANCH_03", "[lu] octet : nom trouvé dans le code (« ev_branch_03 »)"),
}


def default_code_bin():
    work = sorted((GAME_DIR / "Data" / "Work").glob("*/source/code.bin"))
    if not work:
        sys.exit("code.bin introuvable dans Data\\Work : lance le jeu une fois, ou donne son chemin")
    return work[0]


def scan(code):
    """identifiant -> Counter(type d'appel)"""
    uses = collections.defaultdict(collections.Counter)
    regs = {}
    n = len(code) // 4
    for i in range(n):
        w = struct.unpack_from("<I", code, i * 4)[0]
        addr = BASE + i * 4
        if w >> 28 != 0xE:  # seulement les instructions sans condition
            regs.clear()
            continue
        if w & 0x0F7F0000 == 0x051F0000:  # ldr rd, [pc, #±imm]
            imm = w & 0xFFF
            lit = addr + 8 + (imm if w & 0x00800000 else -imm)
            o = lit - BASE
            if 0 <= o <= len(code) - 4:
                regs[(w >> 12) & 0xF] = struct.unpack_from("<I", code, o)[0]
            continue
        if w & 0x0FEF0FF0 == 0x01A00000:  # mov rd, rn
            rn, rd = w & 0xF, (w >> 12) & 0xF
            if rn in regs:
                regs[rd] = regs[rn]
            else:
                regs.pop(rd, None)
            continue
        if w & 0x0F000000 == 0x0B000000:  # bl
            off = w & 0xFFFFFF
            if off & 0x800000:
                off -= 0x1000000
            target = addr + 8 + off * 4
            if target in FUNCS and 0 in regs:
                uses[regs[0]][FUNCS[target]] += 1
            regs.clear()
            continue
        if w & 0x0E000000 in (0x0A000000,) or (w & 0x0FFFFFF0) == 0x012FFF10:  # b, bx : fin de séquence
            regs.clear()
            continue
        rd = (w >> 12) & 0xF  # toute autre instruction peut écrire rd : on l'oublie
        regs.pop(rd, None)
    return uses


# --- scripts décompilés (XtractQuery) -------------------------------------------------------------
SCRIPT_FLAG = re.compile(r'(set|get)_global_(bit|byte)_flag\(\s*(?:0x([0-9A-Fa-f]{8})h|"([^"]*)")')


def scan_scripts(folder):
    """identifiant -> [Counter(get/set/byte_get/byte_set), {scripts}, nom en clair ou None], et les
    chaînes et cartes vues (pour retrouver des noms)."""
    flags, strings, maps = {}, set(), set()
    for f in sorted(Path(folder).glob("*.txt")):
        t = f.read_text(encoding="utf-8", errors="replace")
        script = re.sub(r"^seq__|\.xq\.txt$", "", f.name).split("__")[-1]
        for m in SCRIPT_FLAG.finditer(t):
            fid = int(m.group(3), 16) if m.group(3) else zlib.crc32(m.group(4).encode())
            e = flags.setdefault(fid, [collections.Counter(), set(), None])
            e[0][("byte_" if m.group(2) == "byte" else "") + m.group(1)] += 1
            e[1].add(script)
            if m.group(4):
                e[2] = m.group(4)
        strings.update(re.findall(r'"([A-Za-z0-9_]{2,40})"', t))
        maps.update(re.findall(r"\b([te]\d{3}[a-z]\d{2})\b", t))
    return flags, strings, maps


def candidate_names(strings, maps):
    """noms possibles d'après les familles vues dans les scripts (ev50_6100, hlp_0920, warp_t501i01...)"""
    c = set(strings)
    for a in range(100):
        c.update(f"ev{a:02d}_{b:04d}" for b in range(10000))
        for b in range(0, 10000, 10):
            c.add(f"ev{a:02d}_btl{b:04d}")
            c.update(f"ev{a:02d}_{b:04d}_{k:02d}" for k in range(1, 10))
    c.update(f"hlp_{b:04d}" for b in range(10000))
    for mp in maps:
        c.add("warp_" + mp)
        c.update(f"{mp}_shortcut_{k:02d}" for k in range(1, 10))
    return {zlib.crc32(n.encode()): n for n in c}


def main():
    args = sys.argv[1:]
    scripts = None
    if "--scripts" in args:
        k = args.index("--scripts")
        scripts = args[k + 1]
        del args[k:k + 2]
    path = Path(args[0]) if args else default_code_bin()
    print("lecture de", path, flush=True)
    uses = scan(path.read_bytes())
    in_scripts, names = {}, {}
    if scripts:
        in_scripts, strings, maps = scan_scripts(scripts)
        found = candidate_names(strings, maps)
        names = {k: e[2] or found.get(k) for k, e in in_scripts.items() if e[2] or k in found}
        for k, e in in_scripts.items():
            uses.setdefault(k, collections.Counter()).update(e[0])
        print(f"scripts : {len(in_scripts)} drapeaux globaux, {len(names)} noms retrouvés", flush=True)
    else:
        print("(sans --scripts : seulement les drapeaux du code ; voir data/scripts/dump_scripts.py)", flush=True)

    def macro(k):
        if k in KNOWN:
            return KNOWN[k][0]
        if k in names:
            return re.sub(r"[^A-Z0-9]+", "_", names[k].upper()).strip("_")
        return None

    ids = sorted(uses, key=lambda k: (macro(k) is None, -sum(uses[k].values()), k))
    print(f"{len(ids)} drapeaux, {sum(macro(k) is not None for k in ids)} avec un nom", flush=True)

    def kind(c):
        b = c["byte_get"] + c["byte_set"]
        return "octet" if b and not (c["get"] + c["set"]) else "bit" if not b else "bit+octet"

    def desc(k):
        c = uses[k]
        d = f"{kind(c)}, lu {c['get'] + c['byte_get']} fois, écrit {c['set'] + c['byte_set']} fois"
        if k in in_scripts:
            where = sorted(in_scripts[k][1])
            d += " ; scripts : " + ", ".join(where[:3]) + (f" (+{len(where) - 3})" if len(where) > 3 else "")
        return d

    lines = [
        "// Généré par data/scripts/gen_flags.py depuis le code et les scripts du jeu : ne pas modifier à la main.",
        "//",
        "// Drapeaux d'histoire globaux (api->flag_get / flag_set, flag_byte_get / flag_byte_set).",
        "// Le jeu ne garde que l'empreinte 32 bits (CRC32) de leur nom : YW3_FLAG_ID_<HEX> pour tous ceux",
        "// que son code ou ses scripts utilisent, et un nom pour ceux qu'on a retrouvés (écrits en clair",
        "// dans un script, ou de la même famille : ev50_6100, hlp_0920, warp_t501i01...) ou compris",
        "// (KNOWN dans le script). « bit » = flag_get / flag_set, « octet » = flag_byte_get / flag_byte_set.",
        "// Avant tout essai : sauvegarder, noter la valeur, la remettre après.",
        "",
        "#ifndef YW3_FLAGS_H",
        "#define YW3_FLAGS_H",
        "",
        "/* --- drapeaux nommés --- */",
    ]
    seen = set()
    for k in ids:
        name = macro(k)
        if name and name not in seen:
            seen.add(name)
            role = KNOWN[k][1] + " ; " if k in KNOWN else ""
            lines.append(f"#define YW3_FLAG_{name:<28} 0x{k:08x}u /* {role}{desc(k)} */")
    for k, (name, role) in KNOWN.items():
        if k not in uses:
            lines.append(f"#define YW3_FLAG_{name:<28} 0x{k:08x}u /* {role} */")
    lines += ["", "/* --- tous les drapeaux utilisés par le code ou les scripts --- */"]
    for k in ids:
        lines.append(f"#define YW3_FLAG_ID_{k:08X} 0x{k:08x}u /* {desc(k)} */")
    lines += [
        "",
        "#ifdef YW3_FLAGS_TABLE",
        "typedef struct Yw3FlagInfo {",
        "    uint32_t id;",
        "    const char *name; /* « ev50_6100 », « ARGENT_MAX_999999 », ou NULL si inconnu */",
        "    int byte;         /* 1 : drapeau octet, 0 : bit */",
        "    const char *info; /* rôle ou utilisation */",
        "} Yw3FlagInfo;",
        "static const Yw3FlagInfo yw3_flag_table[] = {",
    ]
    for k in ids:
        role = KNOWN[k][1] + " ; " if k in KNOWN else ""
        name = KNOWN[k][0] if k in KNOWN else names.get(k)
        byte = 1 if kind(uses[k]) == "octet" else 0
        info = (role + desc(k)).replace('"', "'")
        lines.append(f'    {{0x{k:08x}u, {chr(34) + name + chr(34) if name else "NULL"}, {byte}, "{info}"}},')
    lines += [
        "};",
        "#define YW3_FLAG_TABLE_COUNT ((int)(sizeof yw3_flag_table / sizeof yw3_flag_table[0]))",
        "#endif /* YW3_FLAGS_TABLE */",
        "",
        "#endif /* YW3_FLAGS_H */",
        "",
    ]
    DST.write_text("\n".join(lines), encoding="utf-8")
    print("écrit", DST, flush=True)


if __name__ == "__main__":
    main()
