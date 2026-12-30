"""Contrôle le résultat du test de conflits (voir LISEZMOI.md).  python verifier.py DOSSIER [--jeu DOSSIER_DU_JEU]"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "data" / "scripts"))
import tables as t  # noqa: E402

out = Path(sys.argv[1])
if "--jeu" in sys.argv:
    game_dir = Path(sys.argv[sys.argv.index("--jeu") + 1])
else:
    game_dir = t.GAME_DIR
game = t.Game((game_dir / "Data" / "LastGame.txt").read_text(encoding="utf-8-sig").splitlines()[0].strip())
failed = 0


def check(what, got, want):
    global failed
    failed += got != want
    print(("OK      " if got == want else "ERREUR  ") + what + ("" if got == want else f" : {got!r}, attendu {want!r}"))


def patched(path):
    return (out / "mods" / "~patches" / "include" / path).read_bytes()


path = game.table("objets")[0]
rows = {v[0]: v for name, v, _ in t.cfg_rows(patched(path)) if name == "ITEM_CONSUME"}
before = {v[0]: v for name, v, _ in t.cfg_rows(game.read(path)) if name == "ITEM_CONSUME"}
price, most = t.column_index("ITEM_CONSUME", "prix"), t.column_index("ITEM_CONSUME", "maximum")
added = t.crc("test_conflits_objet")


def item(name):
    return rows[game.ident("item:" + name)]


check("colonnes différentes", (item("Carotte")[price], item("Carotte")[most]), (500, 50))
check("même valeur", item("Chewing-gum")[price], 42)
check("calcul sur la valeur de l'autre mod", item("Riz à la prune#1")[price], 200)
check("même colonne : le second gagne", item("Sandwich")[price], 200)
check("objet ajouté puis changé", rows.get(added, [0] * 99)[price], 2)
check("ligne retirée", game.ident("item:Concombre") in rows, False)
check("nombre d'objets", len(rows), len(before))
touched = {game.ident("item:" + n) for n in ("Carotte", "Chewing-gum", "Riz à la prune#1", "Sandwich", "Concombre")}
check("les autres objets n'ont pas changé", [i for i in before if i not in touched and rows.get(i) != before[i]], [])

text = patched("data/res/text/item_text_fr.cfg.bin")
check("texte : le second gagne", ("Nom du premier".encode() + b"\0" in text, b"Nom du second\0" in text), (True, True))

pck = "data/res/map/t101g00/t101g00.pck"
parts = dict(t.xpck(patched(pck)))
enc = next(b for n, b in parts.items() if "_enc_" in n)
watch = next(b for n, b in parts.items() if "_watchmap_" in n)
level = t.column_index("ENCOUNT_CHARA", "niveau")
check("même archive, premier mod", {v[level] for n, v, _ in t.cfg_rows(enc) if n == "ENCOUNT_CHARA" and v[level] > 0}, {33})
bases = [v[3] for n, v, _ in t.cfg_rows(watch) if n == "WM_YOKAI_APPEAR"]
check("même archive, second mod", (game.ident("base:Cigalopin") in bases, game.ident("base:Jibanyan") in bases), (False, True))

w, _, px = t.imgc(patched("data/menu/item_icon/item_0196.xi"))
mid = px[(32 * w + 32) * 4:][:3]
check("icône : la bleue du second", mid[2] > 180 and mid[0] < 80, True)

report = (out / "yw3_modloader_patchs.txt").read_text(encoding="utf-8").splitlines()
check("aucune erreur de patch", [x for x in report if x.startswith("E")], [])
told = {m[1]: (int(m[2]), int(m[3])) for x in report
        if (m := re.match(r"A\t(\w+)\tconflit : \D*(\d+) modif.*?dans (\d+) fichier", x))}
check("conflits signalés chez les deux mods", told, {"a_premier": (6, 4), "b_second": (6, 4)})

print("Tout est bon." if not failed else f"{failed} contrôle(s) en échec.")
sys.exit(bool(failed))
