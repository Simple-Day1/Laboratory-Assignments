#ifndef PLAYER_H
#define PLAYER_H

#include <stdint.h>
#include "constants.h"
#include "stats.h"
#include "entity.h"


typedef enum {
    RELIC_NONE = 0,
    RELIC_RING_GREED,    
    RELIC_BOOTS_SPEED,   
    RELIC_TROLL_STONE    
} RelicEffect;

typedef struct {
    RelicEffect effect;
    char name[MAX_NAME_LEN];
} Relic;

typedef struct Player {
    char name[MAX_NAME_LEN];
    int hp;
    int max_hp;
    int stamina;
    int max_stamina;
    int gold;
    int attack;
    int defence; 
    uint8_t x, y;
    uint8_t inventory[INVENTORY_SIZE];
    Relic active_relic;
    Stats player_stats;
    bool has_relic;
} Player;

void print_stats(struct Player *player);
Player* create_player_with_name(Player *existing_player, const char *name);
Player* create_player(Player *existing_player);
void free_player(Player *player);
void print_player_card(const Player *p, int day, int hour,
                       char item_names[MAX_ITEMS][MAX_NAME_LEN]);
void sleep_and_restore(int *current_day, int *current_hour, Player *p);

const char* relic_name(RelicEffect effect);
Relic create_random_relic(void);
void give_or_sell_relic(Player *p, Relic found);

int relic_step_stamina_cost(const Player *p);
int relic_floor_stamina_cost(const Player *p);
int relic_floor_gold_multiplier(const Player *p);
int relic_hp_per_step(const Player *p);
int attack(Player *player, Entity *entity);

#endif