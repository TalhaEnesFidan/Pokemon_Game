/* battle.c */
#include <stdio.h>
#include <string.h>
#include "battle.h"

/* ---------------- Input helpers ---------------- */
static void clearLine(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

static int readIntInRange(char *info, int min, int max) {
    int x;
    while (1) {
        if (info && info[0] != '\0'){
            printf("%s", info);
        }

        if (scanf("%d", &x) != 1) {
            printf("Invalid input! Please enter a number.\n");
            clearLine();
            continue;
        }
        clearLine();

        if (x < min || x > max) {
            printf("Invalid choice! Please enter a number between %d and %d.\n", min, max);
            continue;
        }
        return x;
    }
}

/* Print all 6 pokemons with HP info */
static void printPokemonListWithHP(Player *p) {
    for (int i = 0; i < 6; i++) {
        Pokemon *pk = &p->pokemons[i];
        if (pk->currentHP > 0) {
            printf("%d - %s (HP: %d/%d)\n", i + 1, pk->name, pk->currentHP, pk->maxHP);
        } else {
            printf("%d - %s (HP: 0/%d) (FAINTED)\n", i + 1, pk->name, pk->maxHP);
        }
    }
}

/* Show current pokemon with HP */
static void printCurrentPokemonStatus(Player *p) {
    Pokemon *pk = &p->pokemons[p->currentIndex - 1];
    printf("%s current: %s (HP: %d/%d)\n", p->name, pk->name, pk->currentHP, pk->maxHP);
}

/* Only selecting pokemon with HP > 0 */
static int selectAlivePokemonIndex(Player *p) {
    while (1) {
        int idx = readIntInRange("Please select a Pokemon to switch: ", 1, 6);

        if ((*p).pokemons[idx - 1].currentHP <= 0) {
            printf("That Pokemon has fainted! Please choose another one.\n");
            continue;
        }

        return idx; /* 1 to 6 */
    }
}
// Bring next pokemon
static int nextAlive(Player *p) {
    for (int i = 0; i < 6; i++) {
        if ((*p).pokemons[i].currentHP > 0) return i + 1; /* because must be 1 to 6 */
    }
    return 1;
}

/* ---------------- Type helpers ---------------- */
/* If defender type is "None", multiplier is always 1.0 */
static float typeMultiplier(Type *atkType, char *defTypeName) {
    
    if (defTypeName == NULL || strcmp(defTypeName, "None") == 0){
        return 1.0f;  
    } 

    for (int i = 0; i < TYPE_COUNT; i++) {
        if (strcmp(atkType->effects[i].defName, defTypeName) == 0)
            return atkType->effects[i].multiplier;
    }
    return 1.0f; /* error handle */
}

/* ---------------- Game Round ---------------- */
void gameRound(Player *p1, Player *p2) {
    int action1, action2;
    int move1 = -1, move2 = -1;
    int changed1 = 0, changed2 = 0;

    Pokemon *pk1 = &p1->pokemons[p1->currentIndex - 1];
    Pokemon *pk2 = &p2->pokemons[p2->currentIndex - 1];

    /* ---- Round header with HP ---- */
    printf("\n-------------------- ROUND --------------------\n");
    printCurrentPokemonStatus(p1);
    printCurrentPokemonStatus(p2);
    printf("------------------------------------------------\n");

    /* ---- Player 1 ---- */
    printf("\n%s (%s)\n1 - Attack\n2 - Change Pokemon\n", p1->name, pk1->name);
    action1 = readIntInRange("> ", 1, 2);

    if (action1 == 1) {
        printf("1 - %s\n2 - %s\n3 - %s\n4 - %s\n",
               pk1->moves[0].name, pk1->moves[1].name,
               pk1->moves[2].name, pk1->moves[3].name);
        move1 = readIntInRange("Please select a move: ", 1, 4) - 1; /* 0 to 3 */
    } else {
        printPokemonListWithHP(p1);
        p1->currentIndex = selectAlivePokemonIndex(p1);
        changed1 = 1;
        pk1 = &p1->pokemons[p1->currentIndex - 1];
    }

    /* ---- Player 2 ---- */
    printf("\n%s (%s)\n1 - Attack\n2 - Change Pokemon\n", p2->name, pk2->name);
    action2 = readIntInRange("> ", 1, 2);

    if (action2 == 1) {
        printf("1 - %s\n2 - %s\n3 - %s\n4 - %s\n",
               pk2->moves[0].name, pk2->moves[1].name,
               pk2->moves[2].name, pk2->moves[3].name);
        move2 = readIntInRange("Please select a move: ", 1, 4) - 1;
    } else {
        printPokemonListWithHP(p2);
        p2->currentIndex = selectAlivePokemonIndex(p2);
        changed2 = 1;
        pk2 = &p2->pokemons[p2->currentIndex - 1];
    }

    /* ---- Faster attacks first ---- */
    if (pk1->speed >= pk2->speed) {
        if (!changed1) applyDamage(p1, p2, pk1->moves[move1]);
        if (pk2->currentHP > 0 && !changed2) applyDamage(p2, p1, pk2->moves[move2]);
    } else {
        if (!changed2) applyDamage(p2, p1, pk2->moves[move2]);
        if (pk1->currentHP > 0 && !changed1) applyDamage(p1, p2, pk1->moves[move1]);
    }

    /* ---- If fainted, auto switch ---- */
    if (p1->pokemons[p1->currentIndex - 1].currentHP <= 0)
        p1->currentIndex = nextAlive(p1);

    if (p2->pokemons[p2->currentIndex - 1].currentHP <= 0)
        p2->currentIndex = nextAlive(p2);
}

/* ---------------- Damage ---------------- */
void applyDamage(Player *attacker, Player *defender, Move move) {
    Pokemon *atk = &attacker->pokemons[attacker->currentIndex - 1];
    Pokemon *def = &defender->pokemons[defender->currentIndex - 1];

    float atkStat = (move.category == PHYSICAL) ? (float)atk->attack : (float)atk->spAtk;
    float defStat = (move.category == PHYSICAL) ? (float)def->defense : (float)def->spDef;
    if (defStat <= 0.0f) defStat = 1.0f;

    float t1 = typeMultiplier(&move.type, def->types[0].name);
    float t2 = typeMultiplier(&move.type, def->types[1].name);

    float stab =
        (strcmp(move.type.name, atk->types[0].name) == 0 ||
         strcmp(move.type.name, atk->types[1].name) == 0)
        ? 1.5f : 1.0f;

    int damage = (int)(((float)move.power * (atkStat / defStat)) * t1 * t2 * stab);

    def->currentHP -= damage;
    if (def->currentHP < 0) def->currentHP = 0;

    printf("%s used %s (%d damage)\n", atk->name, move.name, damage);
    printf("%s HP: %d/%d\n", def->name, def->currentHP, def->maxHP);
}
