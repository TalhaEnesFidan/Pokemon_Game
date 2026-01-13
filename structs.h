#ifndef STRUCTS_H
#define STRUCTS_H

/* Constants */
#define TYPE_COUNT 18
#define MOVE_COUNT 486
#define POKEMON_COUNT 1015

typedef struct {
    char atkName[20];
    char defName[20];
    float multiplier;
} TypeEffect;

typedef struct {
    char name[20];
    TypeEffect effects[TYPE_COUNT];
} Type;

typedef enum {
    PHYSICAL,
    SPECIAL
} Category;

typedef struct {
    char name[20];
    Type type;
    Category category;
    int power;
} Move;

typedef struct {
    char name[25];
    Type types[2];
    int maxHP;
    int currentHP;
    int attack, defense, spAtk, spDef, speed;
    Move moves[4];
} Pokemon;

typedef struct {
    char name[25];
    Pokemon pokemons[6];
    int currentIndex;   /* important Game: 1–6 */
} Player;

#endif
