#ifndef MAP_H
#define MAP_H

#include <stdint.h>
#include "player.h"
#include "entity.h"

typedef struct {
    char **tiles;
    char **traps;
    Entity **entities;
    int number_of_entities;
    uint8_t width;
    uint8_t height;
    uint8_t depth;
    uint8_t exit_x, exit_y;
} Map;

Map* generate_floor(int depth);
void free_map(Map *m);
void print_map(const Map *m, const Player *p);
void change_action(char *last_action, size_t buffer_size, const char *new_action);
void write_in_adventure_diary(Player *player, uint8_t depth, int current_day,
                              int current_hour, int count_of_items,
                              int count_of_defeated_monsters);
void run_adventure(Player *p, int *day, int *hour);

void conserve_resources(int gold, int last_item_id, int depth, uint8_t x, uint8_t y);
int load_saved_resources(int *gold, int *last_item_id, int *depth,
                         uint8_t *x, uint8_t *y);

#endif