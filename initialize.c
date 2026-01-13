#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "initialize.h"

/* ----------------- Helper Functions ----------------- */

static int findTypeIndex(Type types[], char *typeName) {
    for (int i = 0; i < TYPE_COUNT; i++) {
        if (strcmp(types[i].name, typeName) == 0){
          return i;  
        }
    }
    return -1;
}

/*"None" is not included in the global Types[18] array.
   For Pokémon with '-' as their second type, only the name field is set to "None".
   During damage calculation, "None" is assumed to have a multiplier of 1.0. */
static void setNoneType(Type *t) {
    memset(t, 0, sizeof(Type));
    strcpy((*t).name, "None");
}
//To choose unique moves for Pokémon
static int pickUniqueIndex(int arr[], int leng) {
    int idx;
    do {
        idx = rand() % leng;
    } while (arr[idx]);
    arr[idx] = 1;
    return idx;
}

/* ----------------- TYPES ----------------- */
void initializeTypes(Type types[]) {
    FILE *f = fopen("types.txt", "r");
    if (!f) {
        printf("Error! types.txt not open!\n");
        exit(1);
    }

    /* types.txt: 18 block
       # attacker type name
       # 18 line: defender type name + multiplier */
    for (int i = 0; i < TYPE_COUNT; i++) {
        char atk[20];
        if (fscanf(f, "%19s", atk) != 1) {
            printf("Error! types.txt (type: %d)\n", i);
            fclose(f);
            exit(1);
        }

        strcpy(types[i].name, atk);

        for (int j = 0; j < TYPE_COUNT; j++) {
            char def[20];
            float mult;
            if (fscanf(f, "%19s %f", def, &mult) != 2) {
                printf("Error! types.txt (type: %d , effect: %d) \n", i, j);
                fclose(f);
                exit(1);
            }
            strcpy(types[i].effects[j].atkName, atk);
            strcpy(types[i].effects[j].defName, def);
            types[i].effects[j].multiplier = mult;
        }
    }

    fclose(f);
}

/* ----------------- MOVES ----------------- */
void initializeMoves(Type types[], Move moves[]) {
    FILE *f = fopen("moves.txt", "r");
    if (!f) {
        printf("Error! moves.txt not open!\n");
        exit(1);
    }

    for (int i = 0; i < MOVE_COUNT; i++) {
        char name[30];
        char typeName[20];
        char cat[20];
        float power;

        if (fscanf(f, "%29s %19s %19s %f", name, typeName, cat, &power) != 4) {
            printf("Error! moves.txt line: %d\n", i + 1);
            fclose(f);
            exit(1);
        }

        strcpy(moves[i].name, name);
        moves[i].power = (int)power;

        int tIdx = findTypeIndex(types, typeName);
        if (tIdx < 0) {
            printf("Error! Move not find %s , Move: %s\n", typeName, name);
            fclose(f);
            exit(1);
        }
        moves[i].type = types[tIdx];

        moves[i].category = (strcmp(cat, "Physical") == 0) ? PHYSICAL : SPECIAL;
    }

    fclose(f);
}

/* ----------------- POKEMONS ----------------- */
void initializePokemons(Type types[], Move moves[], Pokemon pokemons[]) {
    FILE *f = fopen("pokemon.txt", "r");
    if (!f) {
        printf("Error! pokemon.txt not open!\n");
        exit(1);
    }

    for (int i = 0; i < POKEMON_COUNT; i++) {
        char type1[20], type2[20];

        /* pokemon.txt:
           name type1 type2 maxHP attack defense spAtk spDef speed */
        if (fscanf(f, "%29s %19s %19s %d %d %d %d %d %d",
                   pokemons[i].name,
                   type1, type2,
                   &pokemons[i].maxHP,
                   &pokemons[i].attack,
                   &pokemons[i].defense,
                   &pokemons[i].spAtk,
                   &pokemons[i].spDef,
                   &pokemons[i].speed) != 9) {
            printf("Error! pokemon.txt line %d.\n", i + 1);
            fclose(f);
            exit(1);
        }

        pokemons[i].currentHP = pokemons[i].maxHP;

        int t1Idx = findTypeIndex(types, type1);
        if (t1Idx < 0) {
            printf("Error! Pokemon type1 not find: %s , Pokemon: %s\n", type1, pokemons[i].name);
            fclose(f);
            exit(1);
        }
        pokemons[i].types[0] = types[t1Idx];

        if (strcmp(type2, "-") == 0) {
            setNoneType(&pokemons[i].types[1]);
        } else {
            int t2Idx = findTypeIndex(types, type2);
            if (t2Idx < 0) {
                printf("Error! Pokemon type2 not find: %s Pokemon: %s\n", type2, pokemons[i].name);
                fclose(f);
                exit(1);
            }
            pokemons[i].types[1] = types[t2Idx];
        }

        /* 4 unique move */
        int usedMove[MOVE_COUNT];
        memset(usedMove, 0, sizeof(usedMove));
        for (int m = 0; m < 4; m++) {
            int idx = pickUniqueIndex(usedMove, MOVE_COUNT);
            pokemons[i].moves[m] = moves[idx];
        }
    }

    fclose(f);
}

/* ----------------- INITIALIZE ----------------- */
void initialize(Type types[], Move moves[], Pokemon pokemons[], Player *p1, Player *p2) {
     // Initialize random seed important once!
    srand((unsigned)time(NULL));

    initializeTypes(types);
    initializeMoves(types, moves);
    initializePokemons(types, moves, pokemons);

    strcpy((*p1).name, "Player1");
    strcpy((*p2).name, "Player2");

    (*p1).currentIndex = 1; /* Game: 1-6 */
    (*p2).currentIndex = 1; 

    /* 12 unique Pokemon for both players */
    int usedPokemon[POKEMON_COUNT];
    memset(usedPokemon, 0, sizeof(usedPokemon));

    for (int i = 0; i < 6; i++) {
        int idx = pickUniqueIndex(usedPokemon, POKEMON_COUNT);
        (*p1).pokemons[i] = pokemons[idx];
    }
    for (int i = 0; i < 6; i++) {
        int idx = pickUniqueIndex(usedPokemon, POKEMON_COUNT);
        (*p2).pokemons[i] = pokemons[idx];
    }
}
