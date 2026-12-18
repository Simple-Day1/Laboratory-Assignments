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

int load_saved_resources(int *gold, int *last_item_id, int *depth,
                         uint8_t *x, uint8_t *y);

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
                    m->entities[m->number_of_entities] = create_entity(j, i, ENT_TREE, 1, 100, 100, 0, 0, true);
                    m->number_of_entities++;
                }
                else if (r < 35){
                    m->tiles[i][j] = 'R';
                    m->entities[m->number_of_entities] = create_entity(j, i, ENT_ROCK, 2, 100, 100, 0, 0, true);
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
        m->tiles[m->exit_y][m->exit_x] = 'E'; /* было 'X' */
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

    m->tiles[dy][dx] = 'D';

    if (m->depth % 3 == 0){
        while (1) {
            int boss_x = rand() % ((int)m->width - 2) + 1;
            int boss_y = rand() % ((int)m->height - 2) + 1;

            if (m->tiles[boss_y][boss_x] == '.') {
                m->tiles[boss_y][boss_x] = 'B';
                m->entities[m->number_of_entities] = create_entity(boss_x, boss_y, ENT_MONSTER, 9, 300, 300, 12, 5, true);
                m->number_of_entities++;
                break;
            }
        }
    }

    FILE *cf = fopen("corpse.dat", "r");
    if (cf) {
        fclose(cf);
        int c_gold, c_last_item, c_depth;
        uint8_t c_x, c_y;
        if (load_saved_resources(&c_gold, &c_last_item, &c_depth, &c_x, &c_y)) {
            if (c_depth == depth) {
                int bx = c_x, by = c_y;
                if (bx > 0 && bx < m->width - 1 && by > 0 && by < m->height - 1) {
                    char cell = m->tiles[by][bx];
                    if (cell == 'U' || cell == 'D' || cell == 'E' || cell == 'B') {
                        for (int dy2 = -1; dy2 <= 1; dy2++) {
                            for (int dx2 = -1; dx2 <= 1; dx2++) {
                                int nx = bx + dx2, ny = by + dy2;
                                if (nx > 0 && nx < m->width - 1 && ny > 0 && ny < m->height - 1 && m->tiles[ny][nx] == '.') {
                                    bx = nx; by = ny;
                                    goto found_free;
                                }
                            }
                        }
                        found_free: ;
                    }
                    for (int i = 0; i < m->number_of_entities; i++) {
                        if (m->entities[i]->x == bx && m->entities[i]->y == by) {
                            m->entities[i]->is_alive = false;
                            break;
                        }
                    }
                    m->traps[by][bx] = '.';
                    m->tiles[by][bx] = 'X';
                }
            }
        }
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
    fprintf(file, "Количество побеждённых монстров: %d\n", count_of_defeated_monsters);
    fprintf(file, "========================================\n\n");
    fclose(file);
    printf("Результат похода успешно записано в дневник (diary.txt)!\n");
}

void conserve_resources(int gold, int last_item_id, int depth, uint8_t x, uint8_t y){
    FILE *file = fopen("corpse.dat", "w");

    if (file == NULL) {
        printf("Ошибка: не удалось открыть corpse.dat для записи!\n");
        return;
    }

    fprintf(file, "Золото: %d\n", gold);
    fprintf(file, "Последний полученный предмет (ID): %d\n", last_item_id);
    fprintf(file, "Номер этажа: %d\n", depth);
    fprintf(file, "x: %hhu\n", x);
    fprintf(file, "y: %hhu\n", y);

    fclose(file);
}

int load_saved_resources(int *gold, int *last_item_id, int *depth,
                         uint8_t *x, uint8_t *y)
{
    FILE *file = fopen("corpse.dat", "r");
    if (file == NULL) {
        printf("Ошибка: не удалось открыть corpse.dat для чтения!\n");
        return 0;
    }

    char line[256];
    int loaded = 0;

    if (fgets(line, sizeof(line), file) && sscanf(line, "Золото: %d", gold) == 1)
        loaded++;
    if (fgets(line, sizeof(line), file) && sscanf(line, "Последний полученный предмет (ID): %d", last_item_id) == 1)
        loaded++;
    if (fgets(line, sizeof(line), file) && sscanf(line, "Номер этажа: %d", depth) == 1)
        loaded++;
    if (fgets(line, sizeof(line), file) && sscanf(line, "x: %hhu", x) == 1)
        loaded++;
    if (fgets(line, sizeof(line), file) && sscanf(line, "y: %hhu", y) == 1)
        loaded++;

    fclose(file);

    if (loaded != 5) {
        printf("Файл corpse.dat повреждён или неполный (%d/5)\n", loaded);
        return 0;
    }
    return 1;
}

void run_adventure(Player *p, int *day, int *hour)
{
    if (!p) { printf("Нет персонажа!\n"); return; }
    if (p->stamina <= 0) { printf("Нет выносливости для похода!\n"); return; }
    if (*hour == NIGHT_HOUR) { printf("Сейчас ночь, пора спать!\n"); return; }

    srand((unsigned int)time(NULL));
    Map *m = generate_floor(1);
    if (!m) return;

    if (p->player_stats.maximum_reached_floor < 1)
        p->player_stats.maximum_reached_floor = 1;

    char item_names[MAX_ITEMS][MAX_NAME_LEN];
    load_items("items.txt", item_names);

    bool emergency = false;
    bool running = true;

    time_t session_start = time(NULL);
    time_t floor_start   = session_start;

    char last_action[100] = DEFAULT_LAST_ACTION;
    int  losted_hp = 0;
    int  last_damage = 0;
    int  count_of_items = 0;
    int  count_of_defeated_monsters = 0;
    char last_received_item[100] = DEFAULT_LAST_RECEIVED_ITEM;
    int  last_item_id = 0; 

    const char *move_up_action    = MOVE_UP_ACTION;
    const char *move_down_action  = MOVE_DOWN_ACTION;
    const char *move_left_action  = MOVE_LEFT_ACTION;
    const char *move_right_action = MOVE_RIGHT_ACTION;
    const char *farm_tree_action  = FARM_TREE_ACTION;
    const char *farm_rock_action  = FARM_ROCK_ACTION;
    const char *attack_boss_action = ATTACK_BOSS_ACTION;

    p->x = 1; p->y = 1;
    while (m->tiles[p->y][p->x] != '.') {
        p->x = rand() % (m->width - 2) + 1;
        p->y = rand() % (m->height - 2) + 1;
    }

    int conserve_gold = 0;
    int conserve_last_item_id = 0; 
    int conserve_depth = 0;
    uint8_t conserve_x = 0; 
    uint8_t conserve_y = 0;
    int has_corpse = load_saved_resources(&conserve_gold, &conserve_last_item_id, &conserve_depth, &conserve_x, &conserve_y);

    while (running) {
        clear_screen();
        printf("%d, %d, %d, %hhu, %hhu\n", conserve_gold, conserve_last_item_id, conserve_depth, conserve_x, conserve_y);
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
        if      (c == 'w') { change_action(last_action, sizeof(last_action), move_up_action);    ny--; }
        else if (c == 's') { change_action(last_action, sizeof(last_action), move_down_action);  ny++; }
        else if (c == 'a') { change_action(last_action, sizeof(last_action), move_left_action);  nx--; }
        else if (c == 'd') { change_action(last_action, sizeof(last_action), move_right_action); nx++; }
        else continue;

        p->player_stats.number_of_steps += 1;

        char tile = m->tiles[ny][nx];

        if (tile == '#') {
            printf("Там стена!\n");
            wait_for_enter();
            continue;
        }

        if (tile == '+') {
            char choice;
            printf("Тут аптечка. Подобрать? (y/n): ");
            if (scanf(" %c", &choice) == 1 && (choice == 'y' || choice == 'Y')) {
                p->hp += 20;
                if (p->hp > p->max_hp) p->hp = p->max_hp;

                p->player_stats.number_of_collected_first_aid_kits += 1;
                m->tiles[ny][nx] = '.';
                for (int i = 0; i < m->number_of_entities; i++) {
                    if (m->entities[i]->x == nx && m->entities[i]->y == ny) {
                        m->entities[i]->is_alive = false;
                        break;
                    }
                }
                snprintf(last_received_item, sizeof(last_received_item), "Аптечка");
                last_item_id = 0;
                printf("HP восстановлено до %d/%d\n", p->hp, p->max_hp);
                wait_for_enter();
            }
            continue;
        }

        if (tile == 'X') {
            if (has_corpse && conserve_depth == m->depth) {
                p->gold += conserve_gold;
                if (conserve_last_item_id > 0) {
                    for (int itm = 0; itm < INVENTORY_SIZE; itm++) {
                        if (p->inventory[itm] == 0) {
                            p->inventory[itm] = conserve_last_item_id;
                            break;
                        }
                    }
                }
                printf("Вы нашли свой рюкзак! Возвращено %d золота", conserve_gold);
                if (conserve_last_item_id > 0)
                    printf(" и предмет (ID %d)", conserve_last_item_id);
                printf(".\n");
                m->tiles[ny][nx] = '.';
                remove("corpse.dat");
                has_corpse = 0;
                conserve_gold = 0;
                conserve_last_item_id = 0;
                wait_for_enter();
            } else {
                printf("Рюкзак пуст.\n");
                m->tiles[ny][nx] = '.';
                wait_for_enter();
            }
            continue;
        }

        if (tile == 'T' || tile == 'R' || tile == 'M' || tile == 'B') {
            Entity *target = NULL;
            for (int i = 0; i < m->number_of_entities; i++) {
                if (m->entities[i]->is_alive &&
                    m->entities[i]->x == nx && m->entities[i]->y == ny) {
                    target = m->entities[i];
                    break;
                }
            }

            if (!target) {
                printf("Ошибка: объект не найден в памяти.\n");
                wait_for_enter();
                continue;
            }

            char choice;
            printf("Тут '%c'. Взаимодействовать? (y/n): ", tile);
            if (scanf(" %c", &choice) == 1 && (choice == 'y' || choice == 'Y')) {

                int dealt = attack(p, target);
                last_damage = dealt;

                if (dealt > p->player_stats.maximum_damage_dealt_in_a_single_hit)
                    p->player_stats.maximum_damage_dealt_in_a_single_hit = dealt;

                printf("Вы нанесли %d урона. У цели осталось HP: %d\n",
                       dealt, target->hp);

                if (tile == 'T') change_action(last_action, sizeof(last_action), farm_tree_action);
                if (tile == 'R') change_action(last_action, sizeof(last_action), farm_rock_action);
                if (tile == 'M' || tile == 'B')
                    change_action(last_action, sizeof(last_action), attack_boss_action);

                if (target->hp <= 0) {
                    target->is_alive = false;
                    m->tiles[ny][nx] = '.';

                    if (tile == 'T' || tile == 'R') {
                        if (target->drop_item_id > 0) {
                            for (int itm = 0; itm < INVENTORY_SIZE; itm++) {
                                if (p->inventory[itm] == 0) {
                                    p->inventory[itm] = target->drop_item_id;
                                    break;
                                }
                            }
                        }
                        p->player_stats.quantity_of_extracted_resources += 1;
                        count_of_items += 1;

                        if (tile == 'T') {
                            snprintf(last_received_item, sizeof(last_received_item), "Дерево");
                            last_item_id = target->drop_item_id;
                        } else {
                            snprintf(last_received_item, sizeof(last_received_item), "Камень");
                            last_item_id = target->drop_item_id;
                        }
                        printf("Вы получили: %s!\n", item_names[target->drop_item_id]);
                    }
                    else {
                        p->player_stats.number_of_defeated_opponents += 1;
                        count_of_defeated_monsters += 1;

                        if (tile == 'B') {
                            p->gold += 100000;
                            snprintf(last_received_item, sizeof(last_received_item), "Алмаз");
                            last_item_id = target->drop_item_id;
                            printf("Босс побеждён! +100000 золота\n");
                        } else {
                            p->gold += 50;
                            snprintf(last_received_item, sizeof(last_received_item), "Победа");
                            printf("Монстр побеждён! +50 золота\n");
                        }
                    }
                }
                else if (tile == 'M' || tile == 'B') {
                    int dmg = target->attack - p->defence;
                    if (dmg < 1) dmg = 1;

                    p->hp -= dmg;
                    losted_hp = dmg;

                    if (dmg > p->player_stats.maximum_damage_received_in_a_single_hit)
                        p->player_stats.maximum_damage_received_in_a_single_hit = dmg;

                    printf("Противник контратакует! Урон: %d\n", dmg);

                    if (p->hp <= 0) {
                        p->hp = 0;
                        emergency = true;
                        wait_for_enter();
                        break;
                    }
                }

                wait_for_enter();
            }
            continue;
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
            write_in_adventure_diary(p, m->depth, *day, *hour,
                                     count_of_items, count_of_defeated_monsters);
            printf("Вы успешно выбрались из подземелья!\n");
            wait_for_enter();
            running = false;
            break;
        }

        if (m->tiles[p->y][p->x] == 'D') {

            time_t floor_end = time(NULL);
            int floor_time = (int)(floor_end - floor_start);
            if (p->player_stats.minimum_real_time_spent_completing_a_level == 0 ||
                floor_time < p->player_stats.minimum_real_time_spent_completing_a_level) {
                p->player_stats.minimum_real_time_spent_completing_a_level = floor_time;
            }

            p->stamina -= relic_floor_stamina_cost(p);
            *hour += 1;
            if (*hour >= HOURS_PER_DAY) { *hour = 0; *day += 1; }

            if (*hour == NIGHT_HOUR) {
                write_in_adventure_diary(p, m->depth, *day, *hour,
                                         count_of_items, count_of_defeated_monsters);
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

            if (m->depth > p->player_stats.maximum_reached_floor)
                p->player_stats.maximum_reached_floor = m->depth;

            floor_start = time(NULL);  

            p->x = 1; p->y = 1;
            while (m->tiles[p->y][p->x] != '.') {
                p->x = rand() % (m->width - 2) + 1;
                p->y = rand() % (m->height - 2) + 1;
            }
        }
    }

    if (emergency) {
        write_in_adventure_diary(p, m->depth, *day, *hour,
                                 count_of_items, count_of_defeated_monsters);
        printf("Экстренная эвакуация! Вы теряете половину золота.\n");
        int lost_gold = p->gold - p->gold / 2;
        p->gold /= 2;
        int lost_item = last_item_id;
        if (lost_item > 0) {
            for (int i = 0; i < INVENTORY_SIZE; i++) {
                if (p->inventory[i] == lost_item) {
                    p->inventory[i] = 0;
                    break;
                }
            }
        }
        conserve_resources(lost_gold, lost_item, m->depth, p->x, p->y);
        wait_for_enter();
    }

    time_t session_end = time(NULL);
    p->player_stats.total_real_time_spent_playing_as_this_character +=
        (int)(session_end - session_start);

    free_map(m);
}
