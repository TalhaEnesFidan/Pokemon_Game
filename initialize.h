#ifndef INITIALIZE_H
#define INITIALIZE_H

#include "structs.h"

void initialize(Type types[], Move moves[], Pokemon pokemons[],
                Player *p1, Player *p2);

void initializeTypes(Type types[]);
void initializeMoves(Type types[], Move moves[]);
void initializePokemons(Type types[], Move moves[], Pokemon pokemons[]);

#endif
