#ifndef MAP_H
#define MAP_H

#include "player.h"

typedef struct {
    char **tiles;
    char **traps;
    int width;
    int height;
    int depth;
    int exit_x, exit_y;
} Map;

Map* generate_floor(int depth);
void free_map(Map *m);
void print_map(const Map *m, const Player *p);
void run_adventure(Player *p, int *day, int *hour);

#endif