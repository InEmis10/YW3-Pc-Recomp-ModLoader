#ifndef YW3MODLOADER_IMAGEPATCH_H
#define YW3MODLOADER_IMAGEPATCH_H

// PNG d'un mod -> image du jeu (.xi).
#include "assets/l5_format.h"

#include <filesystem>
#include <string>

struct ImageArea {
    int x = 0, y = 0, w = 0, h = 0; // w = 0 : toute l'image du jeu
};

// Pose le PNG sur `area` de l'image `xi` (mis à cette taille s'il en a une autre), transparence comprise.
// Le reste de l'image ne change pas. `note` : remarque à montrer (PNG redimensionné), vide sinon.
bool image_patch(Bytes &xi, const std::filesystem::path &png, ImageArea area, std::string &note, std::string &why);

// Lit une image (fichier, ou son contenu en mémoire) à la taille w x h.
bool image_load(const std::filesystem::path &png, int w, int h, Image &out, std::string &note, std::string &why);
bool image_load(const unsigned char *data, size_t size, int w, int h, Image &out, std::string &why);

#endif // YW3MODLOADER_IMAGEPATCH_H
