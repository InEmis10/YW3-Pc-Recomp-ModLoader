// yw3_rom.dll : la lecture de la ROM du chargeur (common/), en fonctions C pour l'éditeur (tools/editeur, C#).
// Lecture seule. Les tampons rendus se libèrent avec yw3_free. Textes en UTF-8, chemins en UTF-16.
#include "assets/rom_assets.h"
#include "logger.h"

#include <cstdlib>
#include <cstring>
#include <set>
#include <string>

#define EXPORT extern "C" __declspec(dllexport)

namespace {

int give(const void *data, size_t size, uint8_t **out, int *out_size) {
    *out = static_cast<uint8_t *>(std::malloc(size ? size : 1));
    if (!*out) return 0;
    if (size) std::memcpy(*out, data, size);
    *out_size = static_cast<int>(size);
    return 1;
}

int give_lines(const std::set<std::string> &lines, uint8_t **out, int *out_size) {
    std::string all;
    for (const std::string &l : lines) all += l + '\n';
    return give(all.data(), all.size(), out, out_size);
}

} // namespace

EXPORT void yw3_free(uint8_t *data) { std::free(data); }

// À appeler une seule fois, avant le reste : l'archive ouverte le reste jusqu'à la fin du programme.
// Rend les chemins des fichiers de la ROM, un par ligne. 0 : ROM illisible.
EXPORT int yw3_rom_open(const wchar_t *game_dir, const wchar_t *rom, const wchar_t *log_file, uint8_t **out, int *size) {
    log_init("editeur", log_file, true);
    rom_set_game_dir(game_dir);
    rom_set_location(rom);
    std::vector<RomEntry> all;
    if (!rom_list("data/", all) || !rom_list("seq/", all)) return 0; // seq/ : les scripts
    rom_list_copies("data/", all); // fichiers ajoutés par une copie d'archive (Infinite Inferno)
    std::set<std::string> paths;
    for (const RomEntry &f : all) paths.insert(f.path);
    return give_lines(paths, out, size);
}

EXPORT int yw3_rom_read(const char *path, uint8_t **out, int *size) {
    Bytes data;
    return rom_file(path, data) && give(data.data(), data.size(), out, size);
}

// Archives .pck : noms des fichiers, puis l'un d'eux.
EXPORT int yw3_pck_names(const uint8_t *pck, int pck_size, uint8_t **out, int *size) {
    const std::vector<std::string> names = xpck_names(Bytes(pck, pck + pck_size));
    return !names.empty() && give_lines({names.begin(), names.end()}, out, size);
}

EXPORT int yw3_pck_read(const uint8_t *pck, int pck_size, const char *name, uint8_t **out, int *size) {
    Bytes data;
    return xpck_find(Bytes(pck, pck + pck_size), name, data) && give(data.data(), data.size(), out, size);
}

// Un bloc compressé de Level-5 (collisions .xcl, tables des scripts .xq).
EXPORT int yw3_unpack(const uint8_t *data, int data_size, uint8_t **out, int *size) {
    Bytes plain;
    return l5_decompress(data, static_cast<size_t>(data_size), plain) && give(plain.data(), plain.size(), out, size);
}

EXPORT int yw3_pack(const uint8_t *data, int data_size, uint8_t **out, int *size) {
    const Bytes packed = l5_compress(Bytes(data, data + data_size));
    return give(packed.data(), packed.size(), out, size);
}

// Une image .xi : largeur * hauteur * 4 octets, R G B A.
EXPORT int yw3_image(const uint8_t *xi, int xi_size, int *w, int *h, uint8_t **out, int *size) {
    Image image;
    if (!imgc_decode(Bytes(xi, xi + xi_size), image)) return 0;
    *w = image.w, *h = image.h;
    return give(image.rgba.data(), image.rgba.size(), out, size);
}
