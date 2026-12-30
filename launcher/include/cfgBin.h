#ifndef YW3MODLOADER_CFGBIN_H
#define YW3MODLOADER_CFGBIN_H

// Un .cfg.bin Level-5 en mémoire : lignes modifiables, puis réécriture complète.
//
// Fichier : 0x00 nombre de lignes, 0x04 début des textes, 0x08 taille des textes, 0x0C nombre de
// textes. Lignes à 0x10 : u32 clé (CRC32 du nom), u8 nombre de valeurs, types sur 2 bits (0 texte,
// 1 entier, 2 flottant), alignés à 4 (0xFF), puis 32 bits par valeur (texte : sa position dans la zone
// des textes, 0xFFFFFFFF = aucun). Ensuite les textes, puis la table des noms de lignes ; chaque zone
// est alignée à 16 (0xFF).
//
// Listes : X_LIST_BEG [..., n], n lignes X, X_LIST_END (ou X_BEGIN / X_END). Une ligne X peut être
// suivie de lignes à elle (X_REF_..., sous-listes) : ensemble, elles forment un élément.
#include <cstdint>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

uint32_t crc32_text(const std::string &s);

struct CfgRow {
    uint32_t key = 0;
    std::vector<uint8_t> types; // octets tels quels (2 bits par valeur)
    std::vector<uint32_t> values;
    uint32_t tag = 0;           // étiquette pour suivre la ligne d'un patch à l'autre (patchConflicts.h), pas écrite

    uint8_t type(size_t col) const { return types[col / 4] >> (col % 4 * 2) & 3; }
};

class CfgBin {
public:
    enum : uint8_t { kText = 0, kInt = 1, kFloat = 2 };
    static constexpr uint32_t kNoText = 0xFFFFFFFFu;

    std::vector<CfgRow> rows;

    bool read(const uint8_t *b, size_t size, std::string &why);
    std::vector<uint8_t> write() const;

    std::string text(uint32_t pos) const;         // vide si aucun
    uint32_t add_text(const std::string &s);      // position d'un texte identique, sinon ajouté à la fin
    std::string name(uint32_t key) const;         // nom de la ligne ("0x..." si inconnu)

    // La liste qui contient directement les lignes de clé `key` : lignes begin (X_LIST_BEG) et end.
    struct List {
        size_t begin = 0, end = 0;
    };
    bool list_of(size_t row, List &out) const;    // la liste de cette ligne ; false si elle n'en a pas
    bool list_named(const std::string &row_name, List &out) const; // même vide
    bool add_names(const std::vector<std::string> &names); // noms de lignes nouvelles ; false : table des noms inconnue
    bool add_list(const std::string &row_name);   // ajoute la liste vide X_BEGIN / X_END à la fin ; false : pareil
    size_t element_end(size_t row) const;         // après la ligne et celles qui lui appartiennent

    void insert(size_t at, const std::vector<CfgRow> &element); // compteur de la liste compris
    void erase(size_t row);                                     // l'élément entier, compteur compris

private:
    // 1 = début de liste, -1 = fin, 0 = ligne ; base = nom des lignes de la liste
    int marker(uint32_t key, std::string &base) const;
    size_t count(const List &l) const; // éléments de la liste
    void set_count(size_t begin, size_t before, size_t after);

    std::string texts_;
    uint32_t text_count_ = 0;
    std::vector<uint8_t> tail_; // table des noms de lignes
    std::unordered_map<uint32_t, std::string> names_;
    std::unordered_map<std::string, uint32_t> text_at_;
};

#endif // YW3MODLOADER_CFGBIN_H
