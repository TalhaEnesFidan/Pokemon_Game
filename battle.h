#ifndef BATTLE_H
#define BATTLE_H

#include "structs.h"

void gameRound(Player *p1, Player *p2);
void applyDamage(Player *attacker, Player *defender, Move move);

#endif
