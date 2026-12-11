#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <stdbool.h>
#include "map.h"
#include "utils.h"
#include "constants.h"

Map* generate_floor(int depth) {
    int empty_entity_array_slot = 0;
    Map *m = (Map*)malloc(sizeof(Map));
    if (!m) return NULL;

    m->depth = (uint8_t)depth; 
    
    int w = rand() % (MAX_MAP_SIZE - MIN_MAP_SIZE + 1) + MIN_MAP_SIZE;
    int h = rand() % (MAX_MAP_SIZE - MIN_MAP_SIZE + 1) + MIN_MAP_SIZE;
    m->width = (uint8_t)w;
    m->height = (uint8_t)h;

    m->tiles = malloc(m->height * sizeof(char*));
    m->traps = malloc(m->height * sizeof(char*));
    m->entities = malloc((h * w) * sizeof(Entity));
    if (!m->tiles || !m->traps || !m->entities) { }

    for (int i = 0; i < m->height; i++) {
        m->tiles[i] = malloc(m->width * sizeof(char));
        m->traps[i] = malloc(m->width * sizeof(char));
        
        for (int j = 0; j < m->width; j++) {
            if (i == 0 || i == m->height - 1 || j == 0 || j == m->width - 1) {
                m->tiles[i][j] = '#'; 
                m->traps[i][j] = '#';

            } else {
                int r = rand() % 100;
                if (r < 20){
                    m->tiles[i][j] = 'T';
                    m->entities[empty_entity_array_slot] = create_entity(i, j, ENT_TREE, 1, 100, 100, 0, 5, false);
                    empty_entity_array_slot++;
                }
                else if (r < 35){
                    m->tiles[i][j] = 'R';
                    m->entities[empty_entity_array_slot] = create_entity(i, j, ENT_ROCK, 1, 100, 100, 0, 10, false);
                    empty_entity_array_slot++;
                }
                else m->tiles[i][j] = '.';
                
                m->traps[i][j] = (m->tiles[i][j] == '.' && (rand() % 100 < 10)) ? 't' : '.';
                
                if (m->tiles[i][j] == '.') {
                    if (rand() % 100 < 15) m->tiles[i][j] = '~';
                }
            }
        }
    }

    int attempts = 0;
    do {
        m->exit_x = rand() % ((int)m->width - 2) + 1;
        m->exit_y = rand() % ((int)m->height - 2) + 1;
        attempts++;
    } while (m->tiles[m->exit_y][m->exit_x] != '.' && attempts < 1000);
    
    if (m->tiles[m->exit_y][m->exit_x] != '.') {
        m->exit_x = (int)m->width / 2;
        m->exit_y = (int)m->height / 2;
    }
    m->tiles[m->exit_y][m->exit_x] = 'U';

    int dx, dy;
    attempts = 0;
    do {
        dx = rand() % ((int)m->width - 2) + 1;
        dy = rand() % ((int)m->height - 2) + 1;
        attempts++;
    } while ((m->tiles[dy][dx] != '.' || (dx == m->exit_x && dy == m->exit_y)) && attempts < 1000);
    
    if (m->tiles[dy][dx] != '.' || (dx == m->exit_x && dy == m->exit_y)) {
        dx = m->exit_x + 1; 
        dy = m->exit_y;
        if (dx >= m->width - 1) dx = 1; 
    }
    m->tiles[dy][dx] = 'D';

    return m;
}

void free_map(Map *m) {
    if (!m) return;
    if (m->tiles) {
        for (int i = 0; i < m->height; i++) free(m->tiles[i]);
        free(m->tiles);
    }
    if (m->traps) {
        for (int i = 0; i < m->height; i++) free(m->traps[i]);
        free(m->traps);
    }
    printf("Память структуры карты по адресу %p освобождена\n", (void*)m);
    free(m);
}

void print_map(const Map *m, const Player *p) {
    for (int i = 0; i < m->height; i++) {
        for (int j = 0; j < m->width; j++) {
            int dx = j - p->x, dy = i - p->y;
            if (dx*dx + dy*dy <= FOG_RADIUS * FOG_RADIUS) {
                if (i == p->y && j == p->x) printf("@");
                else printf("%c", m->tiles[i][j]);
            } else {
                printf("?");
            }
        }
        printf("\n");
    }
}

void run_adventure(Player *p, int *day, int *hour) {
    if (!p) { printf("Нет персонажа!\n"); return; }
    if (p->stamina <= 0) { printf("Нет выносливости для похода!\n"); return; }
    if (*hour == NIGHT_HOUR) { printf("Сейчас ночь, пора спать!\n"); return; }

    srand((unsigned int)time(NULL));
    Map *m = generate_floor(1);
    if (!m) return;

    bool emergency = false;
    bool running = true;
    
    p->x = 1; p->y = 1;
    while (m->tiles[p->y][p->x] == '#' || m->tiles[p->y][p->x] == 'T' || m->tiles[p->y][p->x] == 'R') {
        p->x = rand() % (m->width - 2) + 1;
        p->y = rand() % (m->height - 2) + 1;
    }

    while (running) {
        clear_screen();
        
        printf("HP: %d/%d | Выносливость: %d/%d | Золото: %d | Этаж: %d | Время: %02d:00\n",
               p->hp, p->max_hp, p->stamina, p->max_stamina, p->gold, m->depth, *hour);
        if (p->has_relic) {
            printf("Реликвия: %s\n", p->active_relic.name);
        }
        
        print_map(m, p);
        printf("W/A/S/D - идти, Q - выйти (найдите 'U')\n> ");

        char cmd[10];
        if (scanf("%9s", cmd) != 1) { clear_stdin(); break; }
        char c = (char)tolower(cmd[0]);
        if (c == 'q') {
            printf("Вы прервали поход. Для выхода найдите 'U'!\n");
            wait_for_enter();
            continue;
        }

        int nx = p->x, ny = p->y;
        if (c == 'w') ny--; else if (c == 's') ny++;
        else if (c == 'a') nx--; else if (c == 'd') nx++;
        else continue;

        if (m->tiles[ny][nx] == '#' || m->tiles[ny][nx] == 'T' || m->tiles[ny][nx] == 'R') continue;

        p->x = nx; p->y = ny;

        p->stamina -= relic_step_stamina_cost(p);

        int regen = relic_hp_per_step(p);
        if (regen > 0 && p->hp < p->max_hp) {
            p->hp += regen;
            if (p->hp > p->max_hp) p->hp = p->max_hp;
        }

        if (p->stamina <= 0) {
            p->stamina = 0;
            emergency = true;
            break;
        }

        if (p->x == m->exit_x && p->y == m->exit_y) {
            printf("Вы успешно выбрались из подземелья!\n");
            wait_for_enter();
            running = false;
            break;
        }

        if (m->tiles[p->y][p->x] == 'D') {
            p->stamina -= relic_floor_stamina_cost(p);
            *hour += 1;
            if (*hour >= HOURS_PER_DAY) { *hour = 0; *day += 1; }
            
            if (*hour == NIGHT_HOUR) { 
                printf("Наступило 02:00! Вы падаете без сил.\n"); 
                emergency = true; break; 
            }

            int gold_reward = BASE_GOLD_MULTIPLIER * m->depth * relic_floor_gold_multiplier(p);
            p->gold += gold_reward;
            printf("Спуск на этаж %d! (+%d золота)\n", m->depth + 1, gold_reward);
            
            if (rand() % 100 < 20) {
                Relic found = create_random_relic();
                give_or_sell_relic(p, found);
            }
            
            wait_for_enter();

            uint8_t current_depth = m->depth;
            free_map(m);
            m = generate_floor(current_depth + 1);
            
            p->x = 1; p->y = 1;
            while (m->tiles[p->y][p->x] == '#' || m->tiles[p->y][p->x] == 'T' || m->tiles[p->y][p->x] == 'R') {
                p->x = rand() % (m->width - 2) + 1;
                p->y = rand() % (m->height - 2) + 1;
            }
        }
    }

    if (emergency) {
        printf("Экстренная эвакуация! Вы теряете половину золота.\n");
        p->gold /= 2;
        wait_for_enter();
    }
    free_map(m);
}