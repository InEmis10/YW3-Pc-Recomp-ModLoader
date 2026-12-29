#ifndef YW3MODLOADER_PARTY_H
#define YW3MODLOADER_PARTY_H

// Équipe (6 places) : api->party_get, api->party_set_level, api->party_set_exp.
//
// Chemin suivi dans le code (commandes get_chara_property_by_party_idx 15154 et set_yokai_level 15300) :
//   - f_0013d020(_, liste, place, 0) : poignée du Yo-kai à cette place. Liste 0 = équipe (6),
//     1 = boîte (322 ou 650), 2 = les deux à la suite. 0 = place vide.
//   - f_0013fea8([0x00906248] + 16, poignée) : fiche du Yo-kai. +8 = ParamID (YW3_YOKAI_...),
//     +44 = expérience, +77 = niveau (octet, 1 à 99, écrit par f_0037e998).
#include "yw3mod.h"

int api_party_get(int slot, Yw3PartyMember *out);
int api_party_set_level(int slot, int level);
int api_party_set_exp(int slot, uint32_t exp);

#endif // YW3MODLOADER_PARTY_H
