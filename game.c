#include <stdio.h>
#include "game.h"
#include "battle.h"

static int alive(Player *p) {
    for (int i = 0; i < 6; i++)
        if (p->pokemons[i].currentHP > 0){
            return 1;
        }
    return 0;
}

void game(Player *p1, Player *p2) {
    while (alive(p1) && alive(p2)){
        gameRound(p1, p2);
    }    
    printf("\n%s wins!\n", alive(p1) ? p1->name : p2->name);
}
