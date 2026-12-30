#ifndef YW3MODLOADER_L5_FORMAT_H
#define YW3MODLOADER_L5_FORMAT_H

// Formats de fichiers Level-5 lus depuis la ROM :
//   - compression Level-5 (en-tête u32 : méthode sur 3 bits, taille >> 3)
//   - XPCK (.xa) : petite archive (images .xi, mises en page...)
//   - IMGC (.xi) : image en tuiles 8x8 (ETC1, RGBA, LA...)
#include <cstdint>
#include <string>
#include <vector>

using Bytes = std::vector<uint8_t>;

// Décompresse un bloc Level-5. Méthodes : 0 aucune, 1 LZ10, 2 Huffman 4 bits, 3 Huffman 8 bits, 4 RLE.
// false si la méthode n'est pas gérée ou si les données sont tronquées.
bool l5_decompress(const uint8_t *src, size_t size, Bytes &out);

// L'inverse : en LZ10 (méthode 1), ou sans compression (méthode 0) si le bloc ne rétrécit pas.
Bytes l5_compress(const Bytes &in);

// Extrait le fichier `name` (ex. "000.xi") d'une archive XPCK.
bool xpck_find(const Bytes &xa, const std::string &name, Bytes &out);

// Où est le fichier `name` dans l'archive XPCK : position et taille en octets (pour le modifier sur place).
bool xpck_locate(const Bytes &xa, const std::string &name, size_t &offset, size_t &size);

// Noms des fichiers d'une archive XPCK. Vide si ce n'en est pas une.
std::vector<std::string> xpck_names(const Bytes &xa);

// Remplace le contenu du fichier `name` d'une archive XPCK, taille différente comprise. false s'il n'y est pas.
bool xpck_replace(Bytes &xa, const std::string &name, const Bytes &file);

// Ajoute le fichier `name` à une archive XPCK. false si ce n'en est pas une, si le nom y est déjà ou si elle est pleine.
bool xpck_add(Bytes &xa, const std::string &name, const Bytes &file);

struct Image {
    int w = 0, h = 0;
    Bytes rgba; // w * h * 4 octets, R G B A
};

// Décode une image IMGC (.xi). Formats gérés : RGBA8888 (0x00), RGBA4444 (0x01), RGBA5551 (0x02), RGB888 (0x03),
// RGB565 (0x04), LA88 (0x0A), LA44 (0x0B), ETC1 (0x1B), ETC1A4 (0x1C) : toutes les images du jeu.
bool imgc_decode(const Bytes &xi, Image &out);

// L'inverse : `original` avec les pixels de `wanted` (même taille), dans le même format. Les tuiles qui ne
// changent pas gardent leurs octets. Tous les formats ci-dessus, sauf RGBA5551 (polices).
bool imgc_encode(const Bytes &original, const Image &wanted, Bytes &out, std::string &why);

#endif // YW3MODLOADER_L5_FORMAT_H
