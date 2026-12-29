"""Extrait les scripts .xq de la ROM (seq/ de yw_a.fa) et les décompile en .txt avec XtractQuery.

    python data/scripts/dump_scripts.py [DOSSIER] [XtractQuery.exe]

DOSSIER (défaut : data/scripts/xq_cache, ignoré par git) reçoit un .xq et un .xq.txt par script,
nommés d'après leur chemin (seq__event__ev50_6100.xq). XtractQuery (défaut : Bureau\\XtractQuery_win_x64)
doit être lancé depuis son dossier (il y lit methodMapping.json et reference/). Compter 15 à 20 min
pour les ~4700 scripts. Les .txt servent à gen_flags.py --scripts DOSSIER.

Ces fichiers viennent de ta ROM : ils restent chez toi (jamais dans le projet ni dans un mod).
"""
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from gen_gui_paths import GAME_DIR, Rom, arc0_files  # noqa: E402

DEFAULT_DIR = Path(__file__).resolve().parent / "xq_cache"
DEFAULT_TOOL = Path.home() / "Desktop" / "XtractQuery_win_x64" / "XtractQuery.exe"


def main():
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else DEFAULT_DIR
    tool = Path(sys.argv[2]) if len(sys.argv) > 2 else DEFAULT_TOOL
    out.mkdir(parents=True, exist_ok=True)
    rom_path = (GAME_DIR / "Data" / "LastGame.txt").read_text(encoding="utf-8-sig").splitlines()[0].strip()
    rom = Rom(rom_path)
    n = 0
    for path, off, size in arc0_files(rom, rom.root_files()["yw_a.fa"], "seq/"):
        if path.endswith(".xq"):
            (out / path.replace("/", "__")).write_bytes(rom.read(off, size))
            n += 1
    print(f"{n} scripts extraits dans {out}", flush=True)
    if not tool.is_file():
        sys.exit(f"XtractQuery introuvable : {tool}")
    print("décompilation (XtractQuery)...", flush=True)
    subprocess.run([str(tool), "-o", "e", "-e", "utf8", "-f", str(out)], cwd=tool.parent,
                   stdout=subprocess.DEVNULL, check=False)
    print(f"{len(list(out.glob('*.txt')))} scripts décompilés", flush=True)


if __name__ == "__main__":
    main()
