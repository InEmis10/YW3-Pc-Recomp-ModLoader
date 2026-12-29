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

// Extrait le fichier `name` (ex. "000.xi") d'une archive XPCK.
bool xpck_find(const Bytes &xa, const std::string &name, Bytes &out);

// Où est le fichier `name` dans l'archive XPCK : position et taille en octets (pour le modifier sur place).
bool xpck_locate(const Bytes &xa, const std::string &name, size_t &offset, size_t &size);

struct Image {
    int w = 0, h = 0;
    Bytes rgba; // w * h * 4 octets, R G B A
};

// Décode une image IMGC (.xi). Formats gérés : RGBA8888 (0x00), RGBA4444 (0x01), RGBA5551 (0x02), RGB888 (0x03),
// RGB565 (0x04), LA88 (0x0A), LA44 (0x0B), ETC1 (0x1B), ETC1A4 (0x1C) : toutes les images du jeu.
bool imgc_decode(const Bytes &xi, Image &out);

#endif // YW3MODLOADER_L5_FORMAT_H
