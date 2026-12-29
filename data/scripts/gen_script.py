"""Génère sdk/include/yw3_script.h (commandes des scripts .xq) et sdk/include/yw3_battles.h (combats).

    python data/scripts/gen_script.py [methodMapping.json] [code.bin]

yw3_script.h
    Le jeu remplit au démarrage une table {numéro de commande, fonction} à 0x00933ddc (1678
    entrées de 8 octets) : f_007fb114 l'écrit avec des « ldr r1, =numéro ; ldr r2, =fonction ;
    stm r0, {r1, r2} ».
    Le script relit ces deux fonctions dans code.bin, et nomme chaque commande avec le
    methodMapping.json de l'outil XtractQuery (noms trouvés par la communauté) quand il en a un.
    Macro : YW3_CMD_<NOM> numéro, et YW3_CMD_ADDR_<NUMÉRO> adresse ARM de la fonction.

yw3_battles.h
    Chaque carte a dans son paquet data/res/map/<carte>/<carte>.pck un <carte>_enc_*.cfg.bin :
      ENCOUNT_TABLE [empreinte du nom du combat, 6 index d'ennemis (-1 : aucun), ...]
      ENCOUNT_CHARA [Yo-kai (YW3_YOKAI_...), niveau, ...]
    plus data/res/battle/common_enc_*.cfg.bin pour les combats communs (boss, événements).
    Le nom du combat (« enc_day_y701000_01 ») n'est que son CRC32 : le script essaie les noms
    habituels (enc_day_, enc_night_, boss_... + code de modèle) pour nommer ceux qu'il peut.
    Macros YW3_BATTLE_<NOM> ; avec YW3_BATTLES_TABLE défini avant yw3mod.h, la table
    yw3_battle_table[] {combat, carte, ennemis, niveaux} (pour api->battle_start).
"""
import re
import struct
import sys
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from gen_gui_paths import GAME_DIR, Rom, arc0_files, decompress  # noqa: E402
from gen_maps import cfg_rows  # noqa: E402

INCLUDE = Path(__file__).resolve().parents[2] / "sdk" / "include"
MAPPING = Path.home() / "Desktop" / "XtractQuery_win_x64" / "methodMapping.json"
BASE = 0x00100000
INIT_FUNCS = (0x007FB114,)
U = lambda x: x & 0xFFFFFFFF
K_TABLE, K_CHARA = zlib.crc32(b"ENCOUNT_TABLE"), zlib.crc32(b"ENCOUNT_CHARA")
NAME_PREFIXES = ("enc_day_", "enc_night_", "enc_", "boss_", "enc_maji_", "enc_fukujin_", "btl_")


def default_code_bin():
    work = sorted((GAME_DIR / "Data" / "Work").glob("*/source/code.bin"))
    if not work:
        sys.exit("code.bin introuvable dans Data\\Work : lance le jeu une fois, ou donne son chemin")
    return work[0]


# --- commandes ----------------------------------------------------------------------------------
def rot_imm(w):
    imm, rot = w & 0xFF, ((w >> 8) & 0xF) * 2
    return U((imm >> rot) | (imm << (32 - rot))) if rot else imm


def command_table(code):
    """[(numéro, adresse)] dans l'ordre d'écriture de la fonction d'initialisation."""
    out = []
    for start in INIT_FUNCS:
        regs, addr = {}, start
        while True:
            w = struct.unpack_from("<I", code, addr - BASE)[0]
            if w == 0xE12FFF1E or (w & 0xFFFF8000) == 0xE8BD8000:  # bx lr / pop {..., pc}
                break
            rd = (w >> 12) & 0xF
            if w & 0x0F7F0000 == 0x051F0000:  # ldr rd, [pc, #±imm]
                imm = w & 0xFFF
                lit = addr + 8 + (imm if w & 0x00800000 else -imm)
                regs[rd] = struct.unpack_from("<I", code, lit - BASE)[0]
            elif w & 0x0FEF0000 == 0x03A00000:  # mov rd, #imm
                regs[rd] = rot_imm(w)
            elif w & 0x0FD00000 == 0x08800000:  # stm rn, {liste}
                regs_list = [r for r in range(16) if w >> r & 1]
                if all(r in regs for r in regs_list):
                    for i in range(0, len(regs_list) - 1, 2):
                        out.append((regs[regs_list[i]], regs[regs_list[i + 1]]))
            addr += 4
    return out


def method_names(path):
    names = {}
    if path.is_file():
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            m = re.match(r'\s*(\d+)\s*:\s*"([^"]+)"', line)
            if m:
                names[int(m.group(1))] = m.group(2)
    return names


def write_script(table, names):
    seen, lines = set(), []
    for num, fn in sorted(dict(table).items()):
        name = names.get(num)
        if name:
            macro = "YW3_CMD_" + re.sub(r"[^A-Z0-9]+", "_", name.upper()).strip("_")
            if macro in seen:
                macro += f"_{num}"
            seen.add(macro)
            lines.append(f"#define {macro:<48} {num}u")
    addrs = [f"#define YW3_CMD_ADDR_{num:<6} 0x{fn:08x}u" for num, fn in sorted(dict(table).items())]
    text = [
        "// Généré par data/scripts/gen_script.py depuis le code du jeu : ne pas modifier à la main.",
        "//",
        "// Commandes des scripts du jeu (.xq), pour api->script_call / api->script_run :",
        "//   api->script_run(YW3_CMD_SET_GLOBAL_BIT_FLAG, \"hi\", 0x0928eb7au, 1);",
        "// Noms : methodMapping.json de l'outil XtractQuery (communauté) ; paramètres décrits là-bas.",
        f"// {len(dict(table))} commandes dans le jeu, {len(lines)} nommées. Les autres : leur numéro directement.",
        "#ifndef YW3_SCRIPT_H",
        "#define YW3_SCRIPT_H",
        "",
        *lines,
        "",
        "// adresse ARM de la fonction de chaque commande (pour hook, ou game_call avec ses arguments)",
        *addrs,
        "",
        "#endif // YW3_SCRIPT_H",
        "",
    ]
    (INCLUDE / "yw3_script.h").write_text("\n".join(text), encoding="utf-8")
    return len(dict(table)), len(lines)


# --- combats ------------------------------------------------------------------------------------
def xpck_files(b):
    """[(nom, données)] d'un paquet XPCK de Level-5."""
    count = struct.unpack_from("<H", b, 4)[0] & 0xFFF
    info, names_off, data, _, names_size = (x * 4 for x in struct.unpack_from("<5H", b, 6))
    names = decompress(b[names_off:names_off + names_size])
    out = []
    for i in range(count):
        _, noff, olo, slo, ohi, shi = struct.unpack_from("<IHHHBB", b, info + i * 12)
        off, size = (olo | ohi << 16) * 4, slo | shi << 16
        out.append((names[noff:names.index(b"\0", noff)].decode("ascii", "replace"), b[data + off:data + off + size]))
    return out


def encounters(b, map_id, out):
    table, chara = [], []
    for key, vals in cfg_rows(b):
        if key == K_TABLE:
            table.append(vals)
        elif key == K_CHARA:
            chara.append(vals)
    for row in table:
        idx = [i for i in row[1:7] if isinstance(i, int) and 0 <= i < len(chara)]
        out.append((U(row[0]), map_id, [(U(chara[i][0]), chara[i][1]) for i in idx]))


def battles(rom):
    root = rom.root_files()
    models, packs, common = set(), [], []
    for path, off, size in arc0_files(rom, root["yw_a.fa"], "data/"):
        m = re.match(r"data/character/([a-z]\d{6})/", path)
        if m:
            models.add(m.group(1))
        m = re.match(r"data/res/map/(\w+)/\1\.pck$", path)
        if m:
            packs.append((m.group(1), off, size))
        if re.match(r"data/res/battle/common_enc.*\.cfg\.bin$", path):
            common.append((off, size))
    out = []
    for off, size in common:
        encounters(rom.read(off, size), 0, out)
    for name, off, size in packs:
        for fname, data in xpck_files(rom.read(off, size)):
            if re.match(rf"{name}_enc_.*\.cfg\.bin$", fname):
                encounters(data, zlib.crc32(name.encode()), out)
    names = {}
    for mdl in sorted(models):
        for p in NAME_PREFIXES:
            for n in [p + mdl] + [f"{p}{mdl}_{k:02d}" for k in range(21)]:
                names[zlib.crc32(n.encode())] = n
    return out, names


def write_battles(rows, names):
    macros, table, seen = [], [], set()
    for battle, map_id, enemies in rows:
        name = names.get(battle)
        if name and battle not in seen:
            macros.append(f"#define YW3_BATTLE_{name.upper():<40} 0x{battle:08x}u")
        seen.add(battle)
        ids = ", ".join(f"0x{y:08x}u" for y, _ in enemies[:6]) or "0"
        lv = ", ".join(str(int(l) if isinstance(l, int) else 0) for _, l in enemies[:6]) or "0"
        table.append(f"    {{0x{battle:08x}u, 0x{map_id:08x}u, {len(enemies[:6])}, {{{ids}}}, {{{lv}}}}},")
    text = [
        "// Généré par data/scripts/gen_script.py depuis la ROM du jeu : ne pas modifier à la main.",
        "//",
        "// Combats de la ROM, pour api->battle_start(combat, carte) : empreinte CRC32 du nom du combat.",
        "// Seuls les noms retrouvés ont une macro ; tous sont dans yw3_battle_table[] (définir",
        "// YW3_BATTLES_TABLE avant d'inclure yw3mod.h), avec leur carte (0 : combat commun) et leurs",
        "// ennemis (YW3_YOKAI_..., niveau).",
        f"// {len(rows)} combats, {len(macros)} nommés.",
        "#ifndef YW3_BATTLES_H",
        "#define YW3_BATTLES_H",
        "",
        *macros,
        "",
        "#ifdef YW3_BATTLES_TABLE",
        "typedef struct Yw3BattleInfo {",
        "    unsigned battle;     /* api->battle_start(battle, map) */",
        "    unsigned map;        /* YW3_MAP_... ; 0 : combat commun (sur place) */",
        "    int count;           /* nombre d'ennemis */",
        "    unsigned yokai[6];   /* YW3_YOKAI_... */",
        "    int level[6];",
        "} Yw3BattleInfo;",
        "static const Yw3BattleInfo yw3_battle_table[] = {",
        *table,
        "};",
        f"#define YW3_BATTLE_TABLE_COUNT {len(table)}",
        "#endif // YW3_BATTLES_TABLE",
        "",
        "#endif // YW3_BATTLES_H",
        "",
    ]
    (INCLUDE / "yw3_battles.h").write_text("\n".join(text), encoding="utf-8")
    return len(rows), len(macros)


def main():
    mapping = Path(sys.argv[1]) if len(sys.argv) > 1 else MAPPING
    code_bin = Path(sys.argv[2]) if len(sys.argv) > 2 else default_code_bin()
    total, named = write_script(command_table(code_bin.read_bytes()), method_names(mapping))
    print(f"yw3_script.h : {total} commandes, {named} nommées" + ("" if mapping.is_file() else
          f" (methodMapping.json introuvable : {mapping})"))
    rom_path = (GAME_DIR / "Data" / "LastGame.txt").read_text(encoding="utf-8-sig").splitlines()[0].strip()
    rows, names = battles(Rom(rom_path))
    total, named = write_battles(rows, names)
    print(f"yw3_battles.h : {total} combats, {named} nommés")


if __name__ == "__main__":
    main()
