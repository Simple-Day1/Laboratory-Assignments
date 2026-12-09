
#include <stdio.h>
#include <stdlib.h> 
#include <time.h>  
#include <ctype.h>  
#include "slippery_ice.h"

#include "constants.h"
#include "utils.h"

void free_map(GameMap *g) {
    if (g->tiles) {
        for (int i = 0; i < g->height; i++) {
            free(g->tiles[i]);
        }
        free(g->tiles);
        g->tiles = NULL;
    }
    if (g->traps) {
        for (int i = 0; i < g->height; i++) {
            free(g->traps[i]);
        }
        free(g->traps);
        g->traps = NULL;
    }
}

bool generate_floor(GameMap *g, bool has_up) {
    free_map(g);

    g->width = rand() % (MAX_MAP_SIZE - MIN_MAP_SIZE + 1) + MIN_MAP_SIZE;
    g->height = rand() % (MAX_MAP_SIZE - MIN_MAP_SIZE + 1) + MIN_MAP_SIZE;
    g->has_up_stair = has_up;

    g->tiles = malloc(g->height * sizeof(char*));
    g->traps = malloc(g->height * sizeof(char*));
    if (!g->tiles || !g->traps) return false;

    for (int i = 0; i < g->height; i++) {
        g->tiles[i] = malloc(g->width * sizeof(char));
        g->traps[i] = malloc(g->width * sizeof(char));
        if (!g->tiles[i] || !g->traps[i]) return false;

        for (int j = 0; j < g->width; j++) {
            if (i == 0 || i == g->height - 1 || j == 0 || j == g->width - 1) {
                g->tiles[i][j] = '#';
                g->traps[i][j] = '#';
            } else {
                int obs_chance = rand() % (OBSTACLE_CHANCE_MAX - OBSTACLE_CHANCE_MIN + 1) + OBSTACLE_CHANCE_MIN;
                int r = rand() % PERCENT;
                
                if (r < obs_chance / 2) {
                    g->tiles[i][j] = 'T';
                } else if (r < obs_chance) {
                    g->tiles[i][j] = 'R';
                } else {
                    g->tiles[i][j] = '.';
                }

                int trap_chance = rand() % (TRAP_CHANCE_MAX - TRAP_CHANCE_MIN + 1) + TRAP_CHANCE_MIN;
                if (g->tiles[i][j] == '.' && (rand() % PERCENT < trap_chance)) {
                    g->traps[i][j] = 't';
                } else {
                    g->traps[i][j] = '.';
                }

                if (g->tiles[i][j] == '.') {
                    int ice_chance = rand() % (ICE_CHANCE_MAX - ICE_CHANCE_MIN + 1) + ICE_CHANCE_MIN;
                    if (rand() % PERCENT < ice_chance) {
                        g->tiles[i][j] = '~';
                    }
                }
            }
        }
    }

    do {
        g->hero_x = rand() % (g->width - 2) + 1;
        g->hero_y = rand() % (g->height - 2) + 1;
    } while (g->tiles[g->hero_y][g->hero_x] != '.');

    do {
        g->stair_down_x = rand() % (g->width - 2) + 1;
        g->stair_down_y = rand() % (g->height - 2) + 1;
    } while (g->tiles[g->stair_down_y][g->stair_down_x] != '.' || 
            (g->stair_down_x == g->hero_x && g->stair_down_y == g->hero_y));

    g->tiles[g->stair_down_y][g->stair_down_x] = 'D';

    if (g->has_up_stair) {
        int placed = 0;
        int dirs[4][2] = {{0,1},{1,0},{0,-1},{-1,0}};
        for (int k = 0; k < 4; k++) {
            int nx = g->hero_x + dirs[k][0];
            int ny = g->hero_y + dirs[k][1];
            if (g->tiles[ny][nx] == '.') {
                g->tiles[ny][nx] = 'U';
                g->stair_up_x = nx; 
                g->stair_up_y = ny;
                placed = 1; 
                break;
            }
        }
        if (!placed) {
            int nx = g->hero_x + 1; 
            if (nx >= g->width - 1) nx = g->hero_x - 1;
            g->tiles[g->hero_y][nx] = 'U';
            g->stair_up_x = nx; 
            g->stair_up_y = g->hero_y;
        }
    } else {
        g->stair_up_x = -1; 
        g->stair_up_y = -1;
    }
    return true;
}

void print_map(const GameMap *g) {
    for (int i = 0; i < g->height; i++) {
        for (int j = 0; j < g->width; j++) {
            int dx = j - g->hero_x;
            int dy = i - g->hero_y;
            if (dx * dx + dy * dy <= FOG_RADIUS * FOG_RADIUS) {
                if (i == g->hero_y && j == g->hero_x) {
                    printf("@");
                } else {
                    printf("%c", g->tiles[i][j]);
                }
            } else {
                printf("?");
            }
        }
        printf("\n");
    }
}

void handle_movement(GameMap *g, int dx, int dy) {
    int nx = g->hero_x + dx;
    int ny = g->hero_y + dy;

    if (nx < 0 || nx >= g->width || ny < 0 || ny >= g->height) return;

    char target = g->tiles[ny][nx];
    
    if (target == '#' || target == 'T' || target == 'R') {
        printf("Путь заблокирован!\n");
        wait_for_enter();
        return;
    }

    g->hero_x = nx;
    g->hero_y = ny;

    if (target == '~') {
        printf("Вы наступили на лёд и скользите!\n");
        
        while (g->tiles[g->hero_y][g->hero_x] == '~') {
            int next_x = g->hero_x + dx;
            int next_y = g->hero_y + dy;
            char next_tile = g->tiles[next_y][next_x];

            if (next_tile == '#' || next_tile == 'T' || next_tile == 'R') {
                break;
            }

            g->hero_x = next_x;
            g->hero_y = next_y;

            if (g->tiles[g->hero_y][g->hero_x] != '~') {
                break;
            }
        }
        
        target = g->tiles[g->hero_y][g->hero_x];
        nx = g->hero_x;
        ny = g->hero_y;

        wait_for_enter();
    }

    if (target == 'D') {
        printf("Вы спускаетесь ниже...\n");
        g->depth++;
        if (!generate_floor(g, true)) {
            printf("Ошибка выделения памяти!\n");
            g->running = false;
        } else {
            wait_for_enter();
        }
    } else if (g->traps[ny][nx] == 't') {
        g->traps[ny][nx] = ',';
        g->tiles[ny][nx] = ',';
        printf("Осторожно, скрипучий пол!\n");
        wait_for_enter();
    } else if (g->traps[ny][nx] == ',') {
        if (rand() % 2 == 0) {
            printf("Пол скрипит!\n");
            wait_for_enter();
        } else {
            printf("Пол с треском проломился! Вы падаете...\n");
            g->depth++;
            if (!generate_floor(g, false)) {
                printf("Ошибка выделения памяти!\n");
                g->running = false;
            } else {
                wait_for_enter();
            }
        }
    }
}

void run_adventure(void) {
    GameMap g = {0};
    g.depth = 1;
    g.running = true;
    srand((unsigned int)time(NULL));

    if (!generate_floor(&g, true)) {
        printf("Ошибка создания карты!\n");
        free_map(&g);
        return;
    }

    while (g.running) {
        clear_screen();
        printf("Этаж: %d\n", g.depth);
        print_map(&g);
        printf("W - вверх, A - влево, S - вниз, D - вправо, Q - выйти\n");
        printf("Команда: ");
        
        char cmd[10];
        if (scanf("%9s", cmd) != 1) {
            clear_stdin();
            break;
        }
        char c = (char)tolower((unsigned char)cmd[0]);

        if (c == 'q') {
            if (g.hero_x == g.stair_up_x && g.hero_y == g.stair_up_y) {
                printf("Вы выбрались из подземелья!\n");
                wait_for_enter();
                g.running = false;
            } else if (g.stair_up_x == -1) {
                printf("Вы на дне! Лестницы наверх нет.\n");
                wait_for_enter();
            } else {
                printf("Выход только на лестнице вверх (U)!\n");
                wait_for_enter();
            }
            continue;
        }

        if (c == 'w') handle_movement(&g, 0, -1);
        else if (c == 's') handle_movement(&g, 0, 1);
        else if (c == 'a') handle_movement(&g, -1, 0);
        else if (c == 'd') handle_movement(&g, 1, 0);
    }

    free_map(&g);
}