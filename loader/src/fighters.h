#ifndef YW3MODLOADER_FIGHTERS_H
#define YW3MODLOADER_FIGHTERS_H

// Combattants : api->fighter_*, on_hit, on_action, YW3_EVENT_FIGHTER_JOIN / FIGHTER_KO / BOSS_PHASE.
//
// Le combat : [[0x009061f8]] + 0x178 = tableau de fiches de 0x630 octets, 0 à 5 côté joueur, 6 à 11
// côté adversaire. Champs et fonctions : yw3_addrs_user.h, partie « Combat ».
//
//   - on_action : détour de f_0068977c, qui lance l'action en tête de file. Bloquer = vider la fiche
//     d'attaque (action + 0x64) avant l'appel : le jeu prend alors son propre chemin d'abandon.
//   - on_hit : après f_006967c4, qui remplit un « coup » par cible (dégâts, soin). Ce qu'on y change
//     sert ensuite aux dégâts et aux animations.
//     La cible (action + 0x1c, partie + 0x79) se change au même moment : le jeu la garde si elle est
//     valable (f_00697154), sinon il en choisit une autre.
//   - arrivée, K.-O. et phases : comparaison des fiches à chaque tick (marche quelle que soit la cause).
//   - effets : f_006af6a4 pose (il gère lui-même les effets contraires), f_006b2c24 retire. Le temps
//     restant est dans la liste d'événements du monde : le jeu enlève 1 à la fin de chaque action.
//   - parties de boss : tableau de fiches à + 0x4a0 ; numéro d'API = combattant | partie << 8.
#include "recomp.h"
#include "yw3mod.h"

#include <string>

void fighters_install(RecompFn (*find)(uint32_t));
void fighters_reset();                       // début de combat
void fighters_tick();                        // à chaque tick, pendant un combat
void fighters_forget(const std::string &mod); // mod planté

// --- fonctions de Yw3Api ---
int api_fighter_get(int index, Yw3Fighter *out);
int api_fighter_set(int index, int what, int value);
int api_fighter_stat(int index, int what);
int api_fighter_ko(int index);
int api_fighter_revive(int index);
int api_fighter_command(int index, uint32_t command);
int api_fighter_effect(int index, int effect, int strength, int turns);
int api_fighter_effect_remove(int index, int effect);
int api_fighter_effect_get(int index, int effect, Yw3Effect *out);
int api_fighter_attack_get(int index, int slot, Yw3Attack *out);
int api_fighter_attack_set(int index, int slot, const Yw3Attack *attack);
int api_on_hit(Yw3HitFn fn, void *user);
int api_on_action(Yw3ActionFn fn, void *user);

#endif // YW3MODLOADER_FIGHTERS_H
