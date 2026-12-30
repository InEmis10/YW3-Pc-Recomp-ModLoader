#ifndef YW3MODLOADER_PATCHVALUES_H
#define YW3MODLOADER_PATCHVALUES_H

// Valeurs écrites dans un patch : nombres, noms du jeu, calculs, comparaisons, options du mod.
#include "gameColumns.h"
#include "json.h"

#include <cstdint>
#include <map>
#include <string>

// --- valeurs d'une case (32 bits) ---
// `type` : CfgBin::kInt ou kFloat ; `column` : pour les noms de valeurs ("feu"), nullptr si aucun.
// Accepte un nombre, true / false, "0x...", "crc:...", "item:...", le nom d'une valeur.
bool value_raw(const Json &v, uint8_t type, const Column *column, uint32_t &raw, std::string &why);

// Un calcul sur la valeur actuelle : "+10", "-5", "x1.5" (ou "*1.5"), "/2", "x150%", "+20%", suivi si on
// veut de "min 1" et / ou "max 999". Une colonne entière est arrondie.
bool is_math(const Json &v);
bool apply_math(const std::string &expr, uint8_t type, uint32_t &raw, std::string &why);

// Une condition de "where" : une valeur (égalité), ">=50", "<10", "!=...", ou une liste (l'une d'elles).
bool matches(const Json &want, uint8_t type, const Column *column, uint32_t raw, std::string &why);

// --- options du mod (info.json) ---
using Options = std::map<std::string, Json>;

// Remplace les "$cle" de toutes les valeurs. false si une option n'existe pas ("$cle" seul dans un texte).
bool fill_options(Json &j, const Options &options, std::string &why);

// "if": "actif", "!actif", "mode=Facile", "niveau>=3", ou une liste (toutes vraies). Absent : vrai.
bool condition_true(const Json *condition, const Options &options, bool &result, std::string &why);

#endif // YW3MODLOADER_PATCHVALUES_H
