#ifndef MAP_H
#define MAP_H

#include <stdint.h>
#include "player.h"
#include "entity.h"

typedef struct {
    char **tiles;
    char **traps;
    Entity **entities;
    uint8_t width;
    uint8_t height;
    uint8_t depth;
    uint8_t exit_x, exit_y;
} Map;

Map* generate_floor(int depth);
void free_map(Map *m);
void print_map(const Map *m, const Player *p);
void run_adventure(Player *p, int *day, int *hour);

#endif