"""Compile la scène de BaseMods (data/basemods/ev_basemods.txt) dans loader/src/base_scene.h.

    python data/scripts/gen_base_scene.py

Le chargeur la donne au jeu sous le nom seq/event/<NAME>.xq. Elle ouvre le menu d'acceptation d'une quête
(paramètre 1 = 1) ou joue sa fin (2) ; le paramètre 0 est la quête. Elle ne contient aucune donnée du jeu : elle
appelle ses fonctions par leur nom. Paramètre 2, en retour : 1 lancée, 2 allée au bout. À relancer après chaque changement du texte.
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from xq_texte import compile_text, load_commands  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
# Le jeu ne garde que les 8 premiers caractères du nom demandé et y ajoute un chiffre (f_003ae060) : 9 caractères, le
# dernier 0, comme ses propres scènes. Celui-ci n'est pas pris (ev98_2220 est la dernière).
NAME = "ev98_9990"


def main():
    data = compile_text((ROOT / "data/basemods/ev_basemods.txt").read_text(encoding="utf-8"), load_commands())
    rows = [", ".join(f"0x{b:02x}" for b in data[i:i + 24]) for i in range(0, len(data), 24)]
    (ROOT / "loader/src/base_scene.h").write_text(
        "// Généré par data/scripts/gen_base_scene.py depuis data/basemods/ev_basemods.txt : ne pas modifier à la main.\n"
        "#ifndef YW3MODLOADER_BASE_SCENE_H\n#define YW3MODLOADER_BASE_SCENE_H\n#include <cstdint>\n\n"
        f'inline constexpr char kBaseSceneName[] = "{NAME}";\n'
        "inline constexpr uint8_t kBaseScene[] = {\n    " + ",\n    ".join(rows) + "};\n\n#endif // YW3MODLOADER_BASE_SCENE_H\n",
        encoding="utf-8", newline="\n")
    print(len(data), "octets")


if __name__ == "__main__":
    main()
