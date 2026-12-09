#ifndef SLIPPERY_ICE_H
#define SLIPPERY_ICE_H

#include <stdbool.h>      
#include "constants.h"    

typedef struct {
    char **tiles;
    char **traps;
    int width;
    int height;
    int hero_x;
    int hero_y;
    int stair_up_x;
    int stair_up_y;
    int stair_down_x;
    int stair_down_y;
    int depth;
    bool has_up_stair;
    bool running;
} GameMap;

void free_map(GameMap *g);
bool generate_floor(GameMap *g, bool has_up);
void print_map(const GameMap *g);
void handle_movement(GameMap *g, int dx, int dy);
void run_adventure(void);

#endif