#ifndef PLAYER_H
#define PLAYER_H

#include "constants.h"

typedef enum {
    PROF_FARMER,
    PROF_LUMBERJACK,
    PROF_MINER,
    PROF_SCOUT
} Profession;

typedef struct {
    char name[MAX_NAME_LEN];
    int hp;
    int max_hp;
    int stamina;
    int max_stamina;
    int gold;
    int x, y;
    int inventory[INVENTORY_SIZE];
    Profession profession;
} Player;

Player* create_player(Player *existing_player);
void free_player(Player *p);
void print_player_card(const Player *p, int day, int hour, char item_names[MAX_ITEMS][MAX_NAME_LEN]);
void sleep_and_restore(int *current_day, int *current_hour, Player *p);

#endif