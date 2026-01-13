#include "structs.h"
#include "initialize.h"
#include "game.h"

int main() {
    static Type types[TYPE_COUNT];
    static Move moves[MOVE_COUNT];
    static Pokemon pokemons[POKEMON_COUNT];
    Player p1, p2;

    initialize(types, moves, pokemons, &p1, &p2);
    game(&p1, &p2);
    return 0;
}
