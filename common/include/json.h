#ifndef YW3MODLOADER_JSON_H
#define YW3MODLOADER_JSON_H

// Lecteur JSON minimal (objets, listes, textes, nombres, vrai / faux / null), partagé par le lanceur
// (patchs) et le chargeur (options des mods).
#include <filesystem>
#include <string>
#include <utility>
#include <vector>

struct Json {
    enum Type { null, boolean, number, text, list, object } type = null;
    bool b = false;
    double num = 0;
    bool integer = false; // nombre écrit sans « . » ni exposant
    std::string str;      // texte, ou le nombre tel qu'il est écrit
    std::vector<Json> items;
    std::vector<std::pair<std::string, Json>> fields;

    const Json *get(const char *key) const;             // nullptr si absent
    const Json *get_any_case(const std::string &key) const; // majuscules ou minuscules
    bool is_text() const { return type == text; }

    static Json of_text(std::string s);
    static Json of_int(long long v);
    static Json of_bool(bool v);
};

bool json_parse(const std::string &s, Json &out, std::string &error);

// Lit un fichier JSON (UTF-8, avec ou sans marque de début). false et `error` si ça ne va pas.
bool json_file(const std::filesystem::path &path, Json &out, std::string &error);

#endif // YW3MODLOADER_JSON_H
