#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>
#include "map.h"
#include "utils.h"
#include "constants.h"
#include "player.h"

Map* generate_floor(int depth) {
    Map *m = (Map*)malloc(sizeof(Map));
    if (!m) return NULL;

    m->depth = (uint8_t)depth; 
    
    int w = rand() % (MAX_MAP_SIZE - MIN_MAP_SIZE + 1) + MIN_MAP_SIZE;
    int h = rand() % (MAX_MAP_SIZE - MIN_MAP_SIZE + 1) + MIN_MAP_SIZE;
    m->width = (uint8_t)w;
    m->height = (uint8_t)h;

    m->tiles = malloc(m->height * sizeof(char*));
    m->traps = malloc(m->height * sizeof(char*));
    
    m->entities = malloc((h * w) * sizeof(Entity*)); 
    m->number_of_entities = 0;

    if (!m->tiles || !m->traps || !m->entities) { return NULL; }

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
                    m->entities[m->number_of_entities] = create_entity(j, i, ENT_TREE, 1, 100, 100, 0, 5, true);
                    m->number_of_entities++;
                }
                else if (r < 35){
                    m->tiles[i][j] = 'R';
                    m->entities[m->number_of_entities] = create_entity(j, i, ENT_ROCK, 2, 100, 100, 0, 10, true);
                    m->number_of_entities++;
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
    if (m->depth % 3 == 0){
        m->tiles[m->exit_y][m->exit_x] = 'X';
    }
    else {
        m->tiles[m->exit_y][m->exit_x] = 'U';
    }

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

        if (m->depth % 3 == 0){
            m->tiles[dy][dx] = 'X';
            
            while (1) {
                int boss_x = rand() % ((int)m->width - 2) + 1;
                int boss_y = rand() % ((int)m->height - 2) + 1;

                if (m->tiles[boss_y][boss_x] == '.') {
                    m->tiles[boss_y][boss_x] = 'B';
                    m->entities[m->number_of_entities] = create_entity(boss_x, boss_y, ENT_MONSTER, 9, 300, 300, 12, 15, true);
                    m->number_of_entities++;
                    break;
                }
            }
        }
        else {
            m->tiles[dy][dx] = 'D';
        }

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
    
    if (m->entities) {
        for (int i = 0; i < m->number_of_entities; i++) {
            free(m->entities[i]); 
        }
        free(m->entities);
    }
    
    printf("Память структуры карты по адресу %p освобождена\n", (void*)m);
    free(m);
}

void print_map(const Map *m, const Player *p) {
    printf("\n");
    char separator[m->width + 1];
    memset(separator, '=', m->width);
    separator[m->width] = '\0';
    printf("%s\n", separator);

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

    printf("%s\n", separator);
    printf("\n");
}

void change_action(char *last_action, size_t buffer_size, const char *new_action){
    snprintf(last_action, buffer_size, new_action);
}

void write_in_adventure_diary(Player *player, uint8_t depth, int current_day, int current_hour, int count_of_items, int count_of_defeated_monsters){
    FILE *file = fopen("diary.txt", "a");
    if (file == NULL) {
        printf("Ошибка: не удалось открыть diary.txt для записи!\n");
        return;
    }
    fprintf(file, "========================================\n");
    fprintf(file, "Фермер: %s\n", player->name);
    fprintf(file, "Время: День %d, %d:00\n", current_day, current_hour);

    fprintf(file, "Этаж: %d\n", depth);
    fprintf(file, "Количество добытых ресурсов: %d\n", count_of_items);
    fprintf(file, "Количество побеждённых монстров: %d %d\n", count_of_defeated_monsters);
    fprintf(file, "========================================\n\n");
    fclose(file);
    printf("Результат похода успешно записано в дневник (diary.txt)!\n");
}

void run_adventure(Player *p, int *day, int *hour) {
    if (!p) { printf("Нет персонажа!\n"); return; }
    if (p->stamina <= 0) { printf("Нет выносливости для похода!\n"); return; }
    if (*hour == NIGHT_HOUR) { printf("Сейчас ночь, пора спать!\n"); return; }

    srand((unsigned int)time(NULL));
    Map *m = generate_floor(1);
    if (!m) return;

    char item_names[MAX_ITEMS][MAX_NAME_LEN];
    load_items("items.txt", item_names);

    bool emergency = false;
    bool running = true;

    char last_action[100] = DEFAULT_LAST_ACTION;
    int losted_hp = 0;
    int last_damage = 0;
    int count_of_items = 0;
    int count_of_defeated_monsters = 0;
    char last_received_item[100] = DEFAULT_LAST_RECEIVED_ITEM;
    const char *move_up_action = MOVE_UP_ACTION;
    const char *move_down_action = MOVE_DOWN_ACTION;
    const char *move_left_action = MOVE_LEFT_ACTION;
    const char *move_right_action = MOVE_RIGHT_ACTION;
    const char *farm_tree_action = FARM_TREE_ACTION;
    const char *farm_rock_action = FARM_ROCK_ACTION;
    const char *attack_boss_action = ATTACK_BOSS_ACTION;
    
    p->x = 1; p->y = 1;
    while (m->tiles[p->y][p->x] != '.') {
        p->x = rand() % (m->width - 2) + 1;
        p->y = rand() % (m->height - 2) + 1;
    }

    while (running) {
        clear_screen();
        printf("HP: %d/%d | Выносливость: %d/%d | Золото: %d | Этаж: %d | Время: %02d:00\n",
               p->hp, p->max_hp, p->stamina, p->max_stamina, p->gold, m->depth, *hour);
        if (p->has_relic) printf("Реликвия: %s\n", p->active_relic.name);
        printf("Последнее действие: %s.\n", last_action);
        printf("Нанесённый урон: %d.\n", last_damage);
        printf("Потеряное HP: %d.\n", losted_hp);
        printf("Последний полученый предмет: %s.\n", last_received_item);
        
        print_map(m, p);
        printf("W/A/S/D - идти, Q - выйти\n> ");

        char cmd[10];
        if (scanf("%9s", cmd) != 1) { clear_stdin(); break; }
        char c = (char)tolower(cmd[0]);

        if (c == 'q') {
            printf("Для выхода найдите 'U'!\n");
            wait_for_enter();
            continue;
        }

        int nx = p->x, ny = p->y;

        if (c == 'w'){
            change_action(last_action, sizeof(last_action), move_up_action);
            ny--;
        }
        else if (c == 's'){
            change_action(last_action, sizeof(last_action), move_down_action);
            ny++;
        }
        else if (c == 'a'){
            change_action(last_action, sizeof(last_action), move_left_action);
            nx--;
        }
        else if (c == 'd'){
            change_action(last_action, sizeof(last_action), move_right_action);
            nx++;
        }
        else continue;

        char tile = m->tiles[ny][nx];

        if (tile == '#') {
            printf("Там стена!\n");
            wait_for_enter();
            continue;
        }

        if (tile == 'T' || tile == 'R' || tile == 'M' || tile == '+' || tile == 'B') {
            Entity *target = NULL;
            for (int i = 0; i < m->number_of_entities; i++) {
                if (m->entities[i]->is_alive && m->entities[i]->x == nx && m->entities[i]->y == ny) {
                    target = m->entities[i];
                    break;
                }
            }

            if (target != NULL) {
                char choice;
                printf("Тут '%c'. Взаимодействовать? (y/n): ", tile);
                if (scanf(" %c", &choice) == 1 && (choice == 'y' || choice == 'Y')) {
                    
                    if (target->hp > 0) {
                        attack(p, target);
                        wait_for_enter();
                    }
                    
                    if (target->hp <= 0) {
                        target->is_alive = false;
                        m->tiles[ny][nx] = '.'; 
                        
                        if (target->drop_item_id > 0) {
                            for (int itm = 0; itm < INVENTORY_SIZE; itm++) {
                                if (p->inventory[itm] == 0) {
                                    p->inventory[itm] = target->drop_item_id;
                                    if (tile == 'T'){
                                        snprintf(last_received_item, sizeof(last_received_item), "Дерево");
                                    }
                                    if (tile == 'R'){
                                        snprintf(last_received_item, sizeof(last_received_item), "Камень");
                                    }
                                    if (tile == 'B'){
                                        p->gold += 100000;
                                        snprintf(last_received_item, sizeof(last_received_item), "Алмаз");
                                    }
                                    count_of_items += 1;
                                    printf("Вы получили: %s!\n", item_names[target->drop_item_id]);
                                    break;
                                }
                            }
                        }
                        wait_for_enter();
                    }

                    if (tile == 'T'){
                        change_action(last_action, sizeof(last_action), farm_tree_action);
                        last_damage = 2;
                    }
                    if (tile == 'R'){
                        change_action(last_action, sizeof(last_action), farm_rock_action);
                        last_damage = 2;
                    }
                    if (tile == 'B'){
                        change_action(last_action, sizeof(last_action), attack_boss_action);
                        last_damage = 2;
                    }
                }
                continue; 
            } else {
                printf("Ошибка: объект не найден в памяти.\n");
                wait_for_enter();
                continue;
            }
        }

        p->x = nx;
        p->y = ny;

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
            write_in_adventure_diary(p, m->depth, *day, *hour, count_of_items, count_of_defeated_monsters);
            wait_for_enter();
            running = false;
            break;
        }

        if (m->tiles[p->y][p->x] == 'D') {
            p->stamina -= relic_floor_stamina_cost(p);
            *hour += 1;
            if (*hour >= HOURS_PER_DAY) { *hour = 0; *day += 1; }
            
            if (*hour == NIGHT_HOUR) { 
                write_in_adventure_diary(p, m->depth, *day, *hour, count_of_items, count_of_defeated_monsters);
                printf("Наступило 02:00! Вы падаете без сил.\n"); 
                emergency = true; 
                break; 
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
            while (m->tiles[p->y][p->x] != '.') {
                p->x = rand() % (m->width - 2) + 1;
                p->y = rand() % (m->height - 2) + 1;
            }
        }
    }

    if (emergency) {
        write_in_adventure_diary(p, m->depth, *day, *hour, count_of_items, count_of_defeated_monsters);
        printf("Экстренная эвакуация! Вы теряете половину золота.\n");
        p->gold /= 2;
        wait_for_enter();
    }
    free_map(m);
}
