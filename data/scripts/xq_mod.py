"""Scripts d'événements (.xq) dans un mod : extraire depuis la ROM, modifier le texte, recompiler.

    python data/scripts/xq_mod.py extraire MOD CHEMIN [CHEMIN...]   ex. seq/event/ev77_1920.xq
    python data/scripts/xq_mod.py compiler MOD
    python data/scripts/xq_mod.py chercher TEXTE                    scripts dont le chemin contient TEXTE

extraire : copie le script de la ROM et le décompile dans mods/MOD/scripts/<chemin>.txt
           (un fichier déjà là n'est pas écrasé : c'est ta version modifiée).
compiler : recompile chaque mods/MOD/scripts/**/*.txt en mods/MOD/include/<chemin>.xq.
           Le jeu remplace alors ce script dans yw_a.fa au lancement (mods de données, include/).

XtractQuery (Bureau\\XtractQuery_win_x64, ou la variable XTRACTQUERY) fait le travail. Testé : un
script décompilé puis recompilé redonne exactement le même texte à la décompilation.

Les scripts viennent de ta ROM : scripts/ et include/seq/ sont ignorés par git (.gitignore).
"""
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from gen_gui_paths import GAME_DIR, Rom, arc0_files  # noqa: E402

PROJECT = Path(__file__).resolve().parents[2]
TOOL = Path(os.environ.get("XTRACTQUERY", Path.home() / "Desktop" / "XtractQuery_win_x64" / "XtractQuery.exe"))


def rom():
    path = (GAME_DIR / "Data" / "LastGame.txt").read_text(encoding="utf-8-sig").splitlines()[0].strip()
    return Rom(path)


def scripts(r):
    for path, off, size in arc0_files(r, r.root_files()["yw_a.fa"], "seq/"):
        if path.endswith(".xq"):
            yield path, off, size


def xtractquery(*args):
    if not TOOL.is_file():
        sys.exit(f"XtractQuery introuvable : {TOOL} (variable XTRACTQUERY pour un autre chemin)")
    # lancé depuis son dossier : il y lit methodMapping.json et reference/
    res = subprocess.run([str(TOOL), *args], cwd=TOOL.parent, capture_output=True, text=True, errors="replace")
    return res.returncode, res.stdout + res.stderr


def mod_dir(name):
    d = PROJECT / "mods" / name
    if not d.is_dir():
        sys.exit(f"mod introuvable : {d}")
    return d


def extraire(name, wanted):
    d = mod_dir(name)
    wanted = {w.replace("\\", "/").lstrip("/") for w in wanted}
    found = {p: (o, s) for p, o, s in scripts(rom()) if p in wanted}
    for w in sorted(wanted - found.keys()):
        print(f"absent de la ROM : {w} (python data/scripts/xq_mod.py chercher ...)")
    with tempfile.TemporaryDirectory() as tmp:
        r = rom()
        for path, (off, size) in sorted(found.items()):
            dest = d / "scripts" / (path[:-3] + ".txt")
            if dest.exists():
                print(f"deja la, garde : {dest.relative_to(PROJECT)}")
                continue
            src = Path(tmp) / Path(path).name
            src.write_bytes(r.read(off, size))
            code, out = xtractquery("-o", "e", "-e", "utf8", "-f", str(src))
            txt = src.with_name(src.name + ".txt")
            if not txt.is_file():
                sys.exit(f"decompilation ratee pour {path} :\n{out}")
            dest.parent.mkdir(parents=True, exist_ok=True)
            shutil.move(str(txt), dest)
            print(f"extrait : {dest.relative_to(PROJECT)}")


def compiler(name):
    d = mod_dir(name)
    base = d / "scripts"
    sources = sorted(base.rglob("*.txt")) if base.is_dir() else []
    if not sources:
        sys.exit(f"aucun script dans {base.relative_to(PROJECT)}")
    errors = 0
    with tempfile.TemporaryDirectory() as tmp:
        for src in sources:
            rel = src.relative_to(base).with_suffix(".xq")  # seq/event/ev77_1920.xq
            work = Path(tmp) / src.name
            shutil.copyfile(src, work)
            code, out = xtractquery("-o", "c", "-t", "xq32", "-e", "utf8", "-f", str(work))
            built = work.with_name(work.name + ".xq")  # XtractQuery écrit <fichier>.txt.xq
            if not built.is_file() or "Ok" not in out:
                errors += 1
                print(f"ERREUR {src.relative_to(PROJECT)} :\n{out.strip()}")
                continue
            dest = d / "include" / rel
            dest.parent.mkdir(parents=True, exist_ok=True)
            shutil.move(str(built), dest)
            print(f"compile : {dest.relative_to(PROJECT)}")
    if errors:
        sys.exit(f"{errors} script(s) en erreur")


def chercher(text):
    n = 0
    for path, _, size in scripts(rom()):
        if text.lower() in path.lower():
            print(f"{path}\t{size} octets")
            n += 1
    print(f"{n} script(s)")


def main():
    if len(sys.argv) >= 4 and sys.argv[1] == "extraire":
        extraire(sys.argv[2], sys.argv[3:])
    elif len(sys.argv) == 3 and sys.argv[1] == "compiler":
        compiler(sys.argv[2])
    elif len(sys.argv) == 3 and sys.argv[1] == "chercher":
        chercher(sys.argv[2])
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
