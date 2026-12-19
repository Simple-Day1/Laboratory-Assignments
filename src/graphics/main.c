#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#include "game_state.h"
#include "game_ui.h"
#include "domain/utils.h"
#include "domain/write_in_diary.h"
#include "domain/save.h"
#include "domain/load.h"
#include "domain/map.h"

/* ---------- поиск ---------- */
static const char* find_case_insensitive(const char *haystack, const char *needle)
{
    if (!*needle) return haystack;
    for (; *haystack; ++haystack) {
        if (tolower((unsigned char)*haystack) == tolower((unsigned char)*needle)) {
            const char *h = haystack;
            const char *n = needle;
            while (*h && *n && tolower((unsigned char)*h) == tolower((unsigned char)*n)) {
                h++; n++;
            }
            if (!*n) return haystack;
        }
    }
    return NULL;
}

static void do_item_search(GameState *g)
{
    int target_id = -1;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(g->search_input, g->item_names[i]) == 0) {
            target_id = i;
            break;
        }
    }

    if (target_id == -1) {
        snprintf(g->search_result_line1, sizeof(g->search_result_line1),
                 "Предмета с названием '%s' нет в каталоге.", g->search_input);
        g->search_result_line2[0] = '\0';
        return;
    }

    snprintf(g->search_result_line1, sizeof(g->search_result_line1),
             "Предмет '%s' (ID: %d):", g->search_input, target_id);

    char slots_buf[256];
    slots_buf[0] = '\0';
    int found = 0;
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        if (g->hero->inventory[i] == target_id) {
            char tmp[16];
            snprintf(tmp, sizeof(tmp), "%d ", i + 1);
            strncat(slots_buf, tmp, sizeof(slots_buf) - strlen(slots_buf) - 1);
            found = 1;
        }
    }
    if (found) {
        snprintf(g->search_result_line2, sizeof(g->search_result_line2),
                 "Находится в слотах: %s", slots_buf);
    } else {
        snprintf(g->search_result_line2, sizeof(g->search_result_line2),
                 "Но в инвентаре сейчас нет ни одного '%s'.", g->search_input);
    }
}

static void do_encyclopedia_search(GameState *g)
{
    FILE *fin = fopen("input.txt", "r");
    if (fin == NULL) {
        snprintf(g->ency_result_message, sizeof(g->ency_result_message),
                 "Ошибка: не удалось открыть input.txt");
        return;
    }
    FILE *fout = fopen("output.txt", "w");
    if (fout == NULL) {
        snprintf(g->ency_result_message, sizeof(g->ency_result_message),
                 "Ошибка: не удалось открыть output.txt для записи");
        fclose(fin);
        return;
    }

    char line[MAX_LINE_LEN];
    char result[MAX_LINE_LEN * 2];
    int line_number = 1, found_count = 0;

    while (fgets(line, sizeof(line), fin)) {
        line[strcspn(line, "\n")] = '\0';
        char *pos = line;
        char *match;
        int line_modified = 0;
        result[0] = '\0';

        while ((match = (char*)find_case_insensitive(pos, g->ency_input)) != NULL) {
            strncat(result, pos, (size_t)(match - pos));
            strcat(result, "[");
            strncat(result, match, strlen(g->ency_input));
            strcat(result, "]");
            pos = match + strlen(g->ency_input);
            line_modified = 1;
        }
        strcat(result, pos);

        if (line_modified) {
            fprintf(fout, "%d. %s\n", line_number, result);
            found_count++;
        }
        line_number++;
    }
    fclose(fin);
    fclose(fout);

    if (found_count > 0)
        snprintf(g->ency_result_message, sizeof(g->ency_result_message),
                 "Найдено %d строк(и). Результат сохранён в output.txt", found_count);
    else
        snprintf(g->ency_result_message, sizeof(g->ency_result_message),
                 "Совпадений не найдено. output.txt пуст.");
}

static void do_save_game(GameState *g)
{
    if (!g->hero) {
        snprintf(g->modal_message, sizeof(g->modal_message),
                 "Сначала создайте персонажа!");
        g->modal = MODAL_MESSAGE;
        return;
    }
    save(g->hero, g->current_day, g->current_hour, g->item_names);
    snprintf(g->modal_message, sizeof(g->modal_message),
             "Состояние успешно сохранено (save.txt)!");
    g->modal = MODAL_MESSAGE;
}

static void do_load_game(GameState *g)
{
    load("save.txt", &g->hero, &g->current_day, &g->current_hour, g->item_names);
    if (g->hero)
        snprintf(g->modal_message, sizeof(g->modal_message),
                 "Игра успешно загружена из save.txt!");
    else
        snprintf(g->modal_message, sizeof(g->modal_message),
                 "Не удалось загрузить сохранение (save.txt).");
    g->modal = MODAL_MESSAGE;
}

static void do_show_stats(GameState *g)
{
    if (!g->hero) {
        snprintf(g->modal_message, sizeof(g->modal_message),
                 "Сначала создайте персонажа!");
        g->modal = MODAL_MESSAGE;
        return;
    }
    print_stats(g->hero);
    g->modal = MODAL_STATS;
}

/* ---------- приключение ---------- */

static int find_entity_at(Map *m, int x, int y)
{
    for (int i = 0; i < m->number_of_entities; i++) {
        if (m->entities[i]->is_alive && m->entities[i]->x == x && m->entities[i]->y == y)
            return i;
    }
    return -1;
}

static void adv_cleanup(GameState *g)
{
    if (g->adv.map) {
        free_map(g->adv.map);
        g->adv.map = NULL;
    }
    g->adv.active = false;
}

static void adv_start(GameState *g)
{
    if (!g->hero) {
        snprintf(g->modal_message, sizeof(g->modal_message),
                 "Сначала создайте персонажа!");
        g->modal = MODAL_MESSAGE;
        return;
    }
    if (g->hero->stamina <= 0) {
        snprintf(g->modal_message, sizeof(g->modal_message),
                 "Нет выносливости для похода!");
        g->modal = MODAL_MESSAGE;
        return;
    }
    if (g->current_hour == NIGHT_HOUR) {
        snprintf(g->modal_message, sizeof(g->modal_message),
                 "Сейчас ночь, пора спать!");
        g->modal = MODAL_MESSAGE;
        return;
    }

    memset(&g->adv, 0, sizeof(g->adv));
    srand((unsigned)time(NULL));
    g->adv.map = generate_floor(1);
    if (!g->adv.map) {
        snprintf(g->modal_message, sizeof(g->modal_message),
                 "Ошибка создания карты!");
        g->modal = MODAL_MESSAGE;
        return;
    }

    g->adv.active = true;
    if (g->hero->player_stats.maximum_reached_floor < 1)
        g->hero->player_stats.maximum_reached_floor = 1;

    strcpy(g->adv.last_action, DEFAULT_LAST_ACTION);
    strcpy(g->adv.last_received_item, DEFAULT_LAST_RECEIVED_ITEM);
    g->adv.session_start = time(NULL);
    g->adv.floor_start   = g->adv.session_start;
    g->adv.hero_yaw      = 180.0f;

    do {
        g->hero->x = (uint8_t)(rand() % (g->adv.map->width - 2) + 1);
        g->hero->y = (uint8_t)(rand() % (g->adv.map->height - 2) + 1);
    } while (g->adv.map->tiles[g->hero->y][g->hero->x] != '.');

    if (FileExists("corpse.dat")) {
        int cg, ci, cd;
        uint8_t cx, cy;
        if (load_saved_resources(&cg, &ci, &cd, &cx, &cy)) {
            g->adv.has_corpse = true;
            g->adv.conserve_gold = cg;
            g->adv.conserve_last_item_id = ci;
            g->adv.conserve_depth = cd;
            g->adv.conserve_x = cx;
            g->adv.conserve_y = cy;
        }
    }
}

static void adv_resolve_interaction(GameState *g, bool yes)
{
    AdventureState *adv = &g->adv;
    Map *m = adv->map;
    Player *p = g->hero;

    if (!yes) {
        adv->modal = ADV_MODAL_NONE;
        return;
    }

    char tile = adv->pending_tile;
    int nx = adv->pending_x, ny = adv->pending_y;

    if (tile == '+') {
        p->hp += 20;
        if (p->hp > p->max_hp) p->hp = p->max_hp;
        p->player_stats.number_of_collected_first_aid_kits += 1;
        m->tiles[ny][nx] = '.';
        int idx = find_entity_at(m, nx, ny);
        if (idx >= 0) m->entities[idx]->is_alive = false;
        snprintf(adv->last_received_item, sizeof(adv->last_received_item), "Аптечка");
        adv->last_item_id = 0;
        snprintf(adv->modal_message, sizeof(adv->modal_message),
                 "HP восстановлено до %d/%d", p->hp, p->max_hp);
        adv->modal = ADV_MODAL_MESSAGE;
        return;
    }

    if (tile == 'T' || tile == 'R' || tile == 'M' || tile == 'B') {
        int idx = adv->pending_entity_idx;
        if (idx < 0 || idx >= m->number_of_entities) {
            adv->modal = ADV_MODAL_NONE;
            return;
        }
        Entity *target = m->entities[idx];

        int dealt = attack(p, target);
        adv->last_damage = dealt;
        if (dealt > p->player_stats.maximum_damage_dealt_in_a_single_hit)
            p->player_stats.maximum_damage_dealt_in_a_single_hit = dealt;

        char msg[512];
        snprintf(msg, sizeof(msg),
                 "Вы нанесли %d урона. У цели осталось HP: %d", dealt, target->hp);

        if (target->hp <= 0) {
            target->is_alive = false;
            m->tiles[ny][nx] = '.';
            if (tile == 'T' || tile == 'R') {
                if (target->drop_item_id > 0) {
                    for (int i = 0; i < INVENTORY_SIZE; i++) {
                        if (p->inventory[i] == 0) {
                            p->inventory[i] = target->drop_item_id;
                            break;
                        }
                    }
                }
                p->player_stats.quantity_of_extracted_resources += 1;
                adv->count_of_items += 1;
                if (tile == 'T')
                    snprintf(adv->last_received_item, sizeof(adv->last_received_item), "Дерево");
                else
                    snprintf(adv->last_received_item, sizeof(adv->last_received_item), "Камень");
                adv->last_item_id = target->drop_item_id;
                strncat(msg, "; Вы получили предмет!", sizeof(msg) - strlen(msg) - 1);
            } else {
p->player_stats.number_of_defeated_opponents += 1;
adv->count_of_defeated_monsters += 1;
if (tile == 'B') {
p->gold += 100000;
snprintf(adv->last_received_item, sizeof(adv->last_received_item), "Алмаз");
adv->last_item_id = target->drop_item_id;
strncat(msg, "; Босс побеждён! +100000 золота", sizeof(msg) - strlen(msg) - 1);
} else {
p->gold += 50;
snprintf(adv->last_received_item, sizeof(adv->last_received_item), "Победа");
strncat(msg, "; Монстр побеждён! +50 золота", sizeof(msg) - strlen(msg) - 1);
}
}
} else if (tile == 'M' || tile == 'B') {
int dmg = target->attack - p->defence;
if (dmg < 1) dmg = 1;
p->hp -= dmg;
adv->losted_hp = dmg;
if (dmg > p->player_stats.maximum_damage_received_in_a_single_hit)
p->player_stats.maximum_damage_received_in_a_single_hit = dmg;
char tmp[128];
snprintf(tmp, sizeof(tmp), "; Противник контратакует! Урон: %d", dmg);
strncat(msg, tmp, sizeof(msg) - strlen(msg) - 1);
if (p->hp <= 0) {
p->hp = 0;
adv->emergency = true;
adv->finish_after_message = true;
int lost_gold = p->gold - p->gold / 2;
p->gold /= 2;
int lost_item = adv->last_item_id;
if (lost_item > 0) {
for (int i = 0; i < INVENTORY_SIZE; i++) {
if (p->inventory[i] == lost_item) {
p->inventory[i] = 0;
break;
}
}
}
conserve_resources(lost_gold, lost_item, m->depth, p->x, p->y);
write_in_adventure_diary(p, m->depth, g->current_day, g->current_hour,
adv->count_of_items, adv->count_of_defeated_monsters);
p->player_stats.total_real_time_spent_playing_as_this_character +=
(int)(time(NULL) - adv->session_start);
strncat(msg, "; Вы погибли!", sizeof(msg) - strlen(msg) - 1);
}
}
snprintf(adv->modal_message, sizeof(adv->modal_message), "%s", msg);
adv->modal = ADV_MODAL_MESSAGE;
return;
}
}
static void adv_try_move(GameState *g, int dx, int dy)
{
AdventureState *adv = &g->adv;
Map *m = adv->map;
Player *p = g->hero;
if (dy == -1) strcpy(adv->last_action, MOVE_UP_ACTION);
else if (dy == 1) strcpy(adv->last_action, MOVE_DOWN_ACTION);
else if (dx == -1) strcpy(adv->last_action, MOVE_LEFT_ACTION);
else if (dx == 1) strcpy(adv->last_action, MOVE_RIGHT_ACTION);
int nx = p->x + dx, ny = p->y + dy;
if (nx < 0 || nx >= m->width || ny < 0 || ny >= m->height) return;
p->player_stats.number_of_steps += 1;
char tile = m->tiles[ny][nx];
if (tile == '#') {
snprintf(adv->last_action, sizeof(adv->last_action), "Там стена!");
return;
}
if (tile == '+') {
adv->pending_x = nx;
adv->pending_y = ny;
adv->pending_tile = '+';
snprintf(adv->modal_message, sizeof(adv->modal_message),
"Тут аптечка. Подобрать? (y/n)");
adv->modal = ADV_MODAL_CONFIRM_INTERACT;
return;
}
if (tile == 'X') {
if (adv->has_corpse && adv->conserve_depth == m->depth) {
p->gold += adv->conserve_gold;
if (adv->conserve_last_item_id > 0) {
for (int i = 0; i < INVENTORY_SIZE; i++) {
if (p->inventory[i] == 0) {
p->inventory[i] = adv->conserve_last_item_id;
break;
}
}
}
snprintf(adv->modal_message, sizeof(adv->modal_message),
"Вы нашли свой рюкзак! Возвращено %d золота", adv->conserve_gold);
remove("corpse.dat");
adv->has_corpse = false;
adv->conserve_gold = 0;
adv->conserve_last_item_id = 0;
} else {
snprintf(adv->modal_message, sizeof(adv->modal_message), "Рюкзак пуст.");
}
m->tiles[ny][nx] = '.';
adv->modal = ADV_MODAL_MESSAGE;
return;
}
if (tile == 'T' || tile == 'R' || tile == 'M' || tile == 'B') {
int idx = find_entity_at(m, nx, ny);
if (idx < 0) {
snprintf(adv->last_action, sizeof(adv->last_action), "Ошибка: объект не найден");
return;
}
adv->pending_entity_idx = idx;
adv->pending_x = nx;
adv->pending_y = ny;
adv->pending_tile = tile;
snprintf(adv->modal_message, sizeof(adv->modal_message),
"Тут '%c'. Взаимодействовать? (y/n)", tile);
adv->modal = ADV_MODAL_CONFIRM_INTERACT;
return;
}
p->x = (uint8_t)nx;
p->y = (uint8_t)ny;
/* ловушки */
if (m->traps[ny][nx] == 't' && m->tiles[ny][nx] == '.') {
m->traps[ny][nx] = ',';
m->tiles[ny][nx] = ',';
snprintf(adv->modal_message, sizeof(adv->modal_message),
"Осторожно, скрипучий пол!");
adv->modal = ADV_MODAL_MESSAGE;
} else if (m->traps[ny][nx] == ',') {
if (rand() % 2 == 0) {
snprintf(adv->modal_message, sizeof(adv->modal_message), "Пол скрипит!");
adv->modal = ADV_MODAL_MESSAGE;
} else {
snprintf(adv->modal_message, sizeof(adv->modal_message),
"Пол с треском проломился! Вы падаете...");
adv->modal = ADV_MODAL_MESSAGE;
int d = m->depth;
free_map(m);
adv->map = generate_floor(d + 1);
m = adv->map;
do {
p->x = (uint8_t)(rand() % (m->width - 2) + 1);
p->y = (uint8_t)(rand() % (m->height - 2) + 1);
} while (m->tiles[p->y][p->x] != '.');
if (m->depth > p->player_stats.maximum_reached_floor)
p->player_stats.maximum_reached_floor = m->depth;
adv->floor_start = time(NULL);
return;
}
}
/* выносливость */
p->stamina -= relic_step_stamina_cost(p);
int regen = relic_hp_per_step(p);
if (regen > 0 && p->hp < p->max_hp) {
p->hp += regen;
if (p->hp > p->max_hp) p->hp = p->max_hp;
}
if (p->stamina <= 0) {
p->stamina = 0;
adv->emergency = true;
adv->finish_after_message = true;
write_in_adventure_diary(p, m->depth, g->current_day, g->current_hour,
adv->count_of_items, adv->count_of_defeated_monsters);
snprintf(adv->modal_message, sizeof(adv->modal_message),
"Вы падаете без сил! Экстренная эвакуация...");
adv->modal = ADV_MODAL_MESSAGE;
int lost_gold = p->gold - p->gold / 2;
p->gold /= 2;
int lost_item = adv->last_item_id;
if (lost_item > 0) {
for (int i = 0; i < INVENTORY_SIZE; i++) {
if (p->inventory[i] == lost_item) {
p->inventory[i] = 0;
break;
}
}
}
conserve_resources(lost_gold, lost_item, m->depth, p->x, p->y);
p->player_stats.total_real_time_spent_playing_as_this_character +=
(int)(time(NULL) - adv->session_start);
return;
}
if (p->x == m->exit_x && p->y == m->exit_y) {
write_in_adventure_diary(p, m->depth, g->current_day, g->current_hour,
adv->count_of_items, adv->count_of_defeated_monsters);
snprintf(adv->modal_message, sizeof(adv->modal_message),
"Вы успешно выбрались из подземелья!");
adv->finish_after_message = true;
adv->modal = ADV_MODAL_MESSAGE;
p->player_stats.total_real_time_spent_playing_as_this_character +=
(int)(time(NULL) - adv->session_start);
return;
}
if (m->tiles[p->y][p->x] == 'D') {
time_t floor_end = time(NULL);
int floor_time = (int)(floor_end - adv->floor_start);
if (p->player_stats.minimum_real_time_spent_completing_a_level == 0 ||
floor_time < p->player_stats.minimum_real_time_spent_completing_a_level)
p->player_stats.minimum_real_time_spent_completing_a_level = floor_time;
p->stamina -= relic_floor_stamina_cost(p);
g->current_hour++;
if (g->current_hour >= HOURS_PER_DAY) {
g->current_hour = 0;
g->current_day++;
}
if (g->current_hour == NIGHT_HOUR) {
write_in_adventure_diary(p, m->depth, g->current_day, g->current_hour,
adv->count_of_items, adv->count_of_defeated_monsters);
snprintf(adv->modal_message, sizeof(adv->modal_message),
"Наступило 02:00! Вы падаете без сил.");
adv->emergency = true;
adv->finish_after_message = true;
adv->modal = ADV_MODAL_MESSAGE;
int lost_gold = p->gold - p->gold / 2;
p->gold /= 2;
int lost_item = adv->last_item_id;
if (lost_item > 0) {
for (int i = 0; i < INVENTORY_SIZE; i++) {
if (p->inventory[i] == lost_item) {
p->inventory[i] = 0;
break;
}
}
}
conserve_resources(lost_gold, lost_item, m->depth, p->x, p->y);
p->player_stats.total_real_time_spent_playing_as_this_character +=
(int)(time(NULL) - adv->session_start);
return;
}
int gold_reward = BASE_GOLD_MULTIPLIER * m->depth * relic_floor_gold_multiplier(p);
p->gold += gold_reward;
bool relic_found = (rand() % 100 < 20);
Relic found = {0};
if (relic_found) found = create_random_relic();
uint8_t cur_depth = m->depth;
free_map(m);
adv->map = generate_floor(cur_depth + 1);
m = adv->map;
if (m->depth > p->player_stats.maximum_reached_floor)
p->player_stats.maximum_reached_floor = m->depth;
adv->floor_start = time(NULL);
do {
p->x = (uint8_t)(rand() % (m->width - 2) + 1);
p->y = (uint8_t)(rand() % (m->height - 2) + 1);
} while (m->tiles[p->y][p->x] != '.');
snprintf(adv->modal_message, sizeof(adv->modal_message),
"Спуск на этаж %d! (+%d золота)", m->depth, gold_reward);
adv->modal = ADV_MODAL_MESSAGE;
if (relic_found) {
adv->pending_relic = found;
adv->after_message_relic = true;
}
return;
}
}
static void adv_update(GameState *g, float dt, Vector2 mouse)
{
(void)dt;
(void)mouse;
AdventureState *adv = &g->adv;
if (!adv->active || !adv->map || !g->hero) return;
float hx = g->hero->x + 0.5f;
float hy = 0.8f;
float hz = g->hero->y + 0.5f;
adv->camera.target = (Vector3){ hx, hy, hz };
adv->camera.position = (Vector3){ hx, hy + 7.0f, hz + 5.0f };
adv->camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
adv->camera.fovy = 45.0f;
adv->camera.projection = CAMERA_PERSPECTIVE;
if (adv->modal != ADV_MODAL_NONE) {
if (adv->modal == ADV_MODAL_CONFIRM_INTERACT) {
if (IsKeyPressed(KEY_Y)) adv_resolve_interaction(g, true);
else if (IsKeyPressed(KEY_N) || IsKeyPressed(KEY_ESCAPE))
adv->modal = ADV_MODAL_NONE;
} else if (adv->modal == ADV_MODAL_MESSAGE) {
if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE) ||
IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
adv->modal = ADV_MODAL_NONE;
if (adv->finish_after_message) {
adv_cleanup(g);
return;
}
if (adv->after_message_relic) {
adv->after_message_relic = false;
adv->modal = ADV_MODAL_RELIC;
snprintf(adv->modal_message, sizeof(adv->modal_message),
"Найдена реликвия: %s. 1 - Надеть, 2 - Продать за 25 золота",
adv->pending_relic.name);
}
}
} else if (adv->modal == ADV_MODAL_RELIC) {
if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1)) {
g->hero->active_relic = adv->pending_relic;
g->hero->has_relic = 1;
strcpy(adv->last_action, "Реликвия надета");
adv->modal = ADV_MODAL_NONE;
} else if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2)) {
g->hero->gold += 25;
strcpy(adv->last_action, "Реликвия продана");
adv->modal = ADV_MODAL_NONE;
}
}
return;
}
if (IsKeyPressed(KEY_W)) { adv->hero_yaw = 180.0f; adv_try_move(g, 0, -1); }
else if (IsKeyPressed(KEY_S)) { adv->hero_yaw = 0.0f; adv_try_move(g, 0, 1); }
else if (IsKeyPressed(KEY_A)) { adv->hero_yaw = 90.0f; adv_try_move(g, -1, 0); }
else if (IsKeyPressed(KEY_D)) { adv->hero_yaw = 270.0f; adv_try_move(g, 1, 0); }
else if (IsKeyPressed(KEY_Q)) {
snprintf(adv->modal_message, sizeof(adv->modal_message),
"Для выхода найдите 'U' или 'E'!");
adv->modal = ADV_MODAL_MESSAGE;
}
}
/* ---------- меню ---------- */
static void handle_menu_click(GameState *g)
{
if (g->hovered_item >= 0) {
switch (g->hovered_item) {
case 0:
if (g->hero == NULL) {
g->name_input[0] = '\0';
g->modal = MODAL_NAME_INPUT;
} else {
g->modal = MODAL_CONFIRM_RECREATE;
}
g->menu_visible = false;
g->time_submenu_open = false;
g->inv_submenu_open = false;
break;
case 1:
if (g->hero == NULL) {
snprintf(g->modal_message, sizeof(g->modal_message),
"Сначала создайте персонажа!");
g->modal = MODAL_MESSAGE;
} else {
g->modal = MODAL_PLAYER_CARD;
}
g->menu_visible = false;
g->time_submenu_open = false;
g->inv_submenu_open = false;
break;
case 2:
g->time_submenu_open = !g->time_submenu_open;
g->inv_submenu_open = false;
break;
case 3:
if (g->hero == NULL) {
snprintf(g->modal_message, sizeof(g->modal_message),
"Сначала создайте персонажа!");
g->modal = MODAL_MESSAGE;
g->menu_visible = false;
g->time_submenu_open = false;
g->inv_submenu_open = false;
} else {
g->inv_submenu_open = !g->inv_submenu_open;
g->time_submenu_open = false;
}
break;
case 4:
if (g->hero == NULL) {
snprintf(g->modal_message, sizeof(g->modal_message),
"Сначала создайте персонажа!");
g->modal = MODAL_MESSAGE;
} else {
g->search_input[0] = '\0';
g->modal = MODAL_SEARCH_INPUT;
}
g->menu_visible = false;
g->time_submenu_open = false;
g->inv_submenu_open = false;
break;
case 5:
if (g->hero == NULL) {
snprintf(g->modal_message, sizeof(g->modal_message),
"Сначала создайте персонажа!");
g->modal = MODAL_MESSAGE;
} else {
write_diary(g->hero, g->current_day, g->current_hour, g->item_names);
snprintf(g->modal_message, sizeof(g->modal_message),
"Состояние успешно записано в дневник (diary.txt)!");
g->modal = MODAL_MESSAGE;
}
g->menu_visible = false;
g->time_submenu_open = false;
g->inv_submenu_open = false;
break;
case 6:
g->ency_input[0] = '\0';
g->modal = MODAL_ENCYCLOPEDIA_INPUT;
g->menu_visible = false;
g->time_submenu_open = false;
g->inv_submenu_open = false;
break;
case 7:
adv_start(g);
break;
case 8:
do_save_game(g);
break;
case 9:
do_load_game(g);
break;
case 10:
do_show_stats(g);
break;
}
if (g->hovered_item != 2 && g->hovered_item != 3) {
g->menu_visible = false;
g->time_submenu_open = false;
g->inv_submenu_open = false;
}
return;
}
if (g->hovered_time_item >= 0) {
switch (g->hovered_time_item) {
case 0:
printf("Текущее время: День %d, %02d:00\n", g->current_day, g->current_hour);
snprintf(g->modal_message, sizeof(g->modal_message),
"Текущее время: День %d, %02d:00",
g->current_day, g->current_hour);
g->modal = MODAL_MESSAGE;
break;
case 1:
g->wait_input[0] = '\0';
g->modal = MODAL_WAIT_INPUT;
break;
case 2:
if (g->hero == NULL) {
snprintf(g->modal_message, sizeof(g->modal_message),
"Сначала создайте персонажа!");
g->modal = MODAL_MESSAGE;
} else {
sleep_and_restore(&g->current_day, &g->current_hour, g->hero);
snprintf(g->modal_message, sizeof(g->modal_message),
"Вы отлично выспались! Наступил День %d, %02d:00.\n"
"HP и выносливость полностью восстановлены.",
g->current_day, g->current_hour);
g->modal = MODAL_MESSAGE;
}
break;
}
g->menu_visible = false;
g->time_submenu_open = false;
g->inv_submenu_open = false;
return;
}
if (g->hovered_inv_item >= 0) {
switch (g->hovered_inv_item) {
case 0:
g->modal = MODAL_INVENTORY_VIEW;
break;
case 1:
g->wait_input[0] = '\0';
g->pending_inv_index = -1;
g->modal = MODAL_INV_PLACE_INDEX;
break;
case 2:
g->wait_input[0] = '\0';
g->modal = MODAL_INV_DISCARD_INDEX;
break;
case 3:
g->wait_input[0] = '\0';
g->modal = MODAL_INV_QUICK_ACCESS_ID;
break;
}
g->menu_visible = false;
g->inv_submenu_open = false;
return;
}
}
static void read_digits_into(char *buf, int buf_size)
{
int cp = GetCharPressed();
while (cp > 0) {
if (cp >= '0' && cp <= '9') {
int len = (int)strlen(buf);
if (len < buf_size - 1) {
buf[len] = (char)cp;
buf[len + 1] = '\0';
}
}
cp = GetCharPressed();
}
if (IsKeyPressed(KEY_BACKSPACE)) {
int len = (int)strlen(buf);
if (len > 0) buf[len - 1] = '\0';
}
}
static void handle_modal_input(GameState *g, Vector2 mouse)
{
switch (g->modal) {
case MODAL_NAME_INPUT: {
int codepoint = GetCharPressed();
while (codepoint > 0) {
if ((codepoint >= 32 && codepoint <= 126) ||
(codepoint >= 1024 && codepoint <= 1105)) {
int size = 0;
const char *utf8 = CodepointToUTF8(codepoint, &size);
if (strlen(g->name_input) + size < MAX_NAME_LEN) {
strcat(g->name_input, utf8);
}
}
codepoint = GetCharPressed();
}
if (IsKeyPressed(KEY_BACKSPACE)) {
int len = (int)strlen(g->name_input);
if (len > 0) {
len--;
while (len > 0 && ((unsigned char)g->name_input[len] & 0xC0) == 0x80) len--;
g->name_input[len] = '\0';
}
}
if (IsKeyPressed(KEY_ENTER)) {
g->hero = create_player_with_name(g->hero, g->name_input);
g->modal = MODAL_NONE;
g->menu_visible = false;
} else if (IsKeyPressed(KEY_ESCAPE)) {
g->modal = MODAL_NONE;
}
break;
}
case MODAL_SEARCH_INPUT: {
int codepoint = GetCharPressed();
while (codepoint > 0) {
if ((codepoint >= 32 && codepoint <= 126) ||
(codepoint >= 1024 && codepoint <= 1105)) {
int size = 0;
const char *utf8 = CodepointToUTF8(codepoint, &size);
if (strlen(g->search_input) + size < MAX_NAME_LEN) {
strcat(g->search_input, utf8);
}
}
codepoint = GetCharPressed();
}
if (IsKeyPressed(KEY_BACKSPACE)) {
int len = (int)strlen(g->search_input);
if (len > 0) {
len--;
while (len > 0 && ((unsigned char)g->search_input[len] & 0xC0) == 0x80) len--;
g->search_input[len] = '\0';
}
}
if (IsKeyPressed(KEY_ENTER)) {
if (strlen(g->search_input) == 0) {
snprintf(g->modal_message, sizeof(g->modal_message),
"Вы не ввели название.");
g->modal = MODAL_MESSAGE;
} else {
do_item_search(g);
g->modal = MODAL_SEARCH_RESULT;
}
} else if (IsKeyPressed(KEY_ESCAPE)) {
g->modal = MODAL_NONE;
}
break;
}
case MODAL_SEARCH_RESULT: {
if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER) ||
IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
g->modal = MODAL_NONE;
}
break;
}
case MODAL_ENCYCLOPEDIA_INPUT: {
int codepoint = GetCharPressed();
while (codepoint > 0) {
if ((codepoint >= 32 && codepoint <= 126) ||
(codepoint >= 1024 && codepoint <= 1105)) {
int size = 0;
const char *utf8 = CodepointToUTF8(codepoint, &size);
if (strlen(g->ency_input) + size < sizeof(g->ency_input)) {
strcat(g->ency_input, utf8);
}
}
codepoint = GetCharPressed();
}
if (IsKeyPressed(KEY_BACKSPACE)) {
int len = (int)strlen(g->ency_input);
if (len > 0) {
len--;
while (len > 0 && ((unsigned char)g->ency_input[len] & 0xC0) == 0x80) len--;
g->ency_input[len] = '\0';
}
}
if (IsKeyPressed(KEY_ENTER)) {
if (strlen(g->ency_input) == 0) {
snprintf(g->modal_message, sizeof(g->modal_message),
"Вы не ввели поисковое слово.");
g->modal = MODAL_MESSAGE;
} else {
do_encyclopedia_search(g);
g->modal = MODAL_ENCYCLOPEDIA_RESULT;
}
} else if (IsKeyPressed(KEY_ESCAPE)) {
g->modal = MODAL_NONE;
}
break;
}
case MODAL_ENCYCLOPEDIA_RESULT: {
if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER) ||
IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
g->modal = MODAL_NONE;
}
break;
}
case MODAL_STATS: {
if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER) ||
IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
g->modal = MODAL_NONE;
}
break;
}
case MODAL_WAIT_INPUT: {
read_digits_into(g->wait_input, sizeof(g->wait_input));
if (IsKeyPressed(KEY_ENTER)) {
int hours = atoi(g->wait_input);
if (hours < 1) {
snprintf(g->modal_message, sizeof(g->modal_message),
"Ошибка ввода: нужно целое число >= 1.");
g->modal = MODAL_MESSAGE;
} else {
bool reached_night = false;
for (int i = 0; i < hours; i++) {
if (g->current_hour == NIGHT_HOUR) {
reached_night = true;
break;
}
g->current_hour++;
if (g->current_hour >= HOURS_PER_DAY) {
g->current_hour = 0;
g->current_day++;
}
}
if (reached_night) {
printf("Вы не можете ждать дальше, наступило 02:00!\n");
snprintf(g->modal_message, sizeof(g->modal_message),
"Вы не можете ждать дальше, наступило 02:00!\n"
"Текущее время: День %d, %02d:00",
g->current_day, g->current_hour);
} else {
printf("Время обновлено: День %d, %02d:00\n", g->current_day, g->current_hour);
snprintf(g->modal_message, sizeof(g->modal_message),
"Время обновлено: День %d, %02d:00",
g->current_day, g->current_hour);
}
g->modal = MODAL_MESSAGE;
}
} else if (IsKeyPressed(KEY_ESCAPE)) {
g->modal = MODAL_NONE;
}
break;
}
case MODAL_INV_PLACE_INDEX: {
read_digits_into(g->wait_input, sizeof(g->wait_input));
if (IsKeyPressed(KEY_ENTER)) {
int idx = atoi(g->wait_input);
if (idx < 0 || idx >= INVENTORY_SIZE) {
snprintf(g->modal_message, sizeof(g->modal_message),
"Индекс должен быть от 0 до %d!", INVENTORY_SIZE - 1);
g->modal = MODAL_MESSAGE;
} else {
g->pending_inv_index = idx;
g->wait_input[0] = '\0';
g->modal = MODAL_INV_PLACE_ID;
}
} else if (IsKeyPressed(KEY_ESCAPE)) {
g->modal = MODAL_NONE;
}
break;
}
case MODAL_INV_PLACE_ID: {
read_digits_into(g->wait_input, sizeof(g->wait_input));
if (IsKeyPressed(KEY_ENTER)) {
int id = atoi(g->wait_input);
if (id < 0 || id >= MAX_ITEMS) {
snprintf(g->modal_message, sizeof(g->modal_message),
"ID должен быть от 0 до %d!", MAX_ITEMS - 1);
g->modal = MODAL_MESSAGE;
} else if (g->hero && g->pending_inv_index >= 0 &&
g->pending_inv_index < INVENTORY_SIZE) {
g->hero->inventory[g->pending_inv_index] = (uint8_t)id;
snprintf(g->modal_message, sizeof(g->modal_message),
"В слот %d положен предмет с ID %d.",
g->pending_inv_index + 1, id);
g->modal = MODAL_MESSAGE;
}
} else if (IsKeyPressed(KEY_ESCAPE)) {
g->modal = MODAL_NONE;
}
break;
}
case MODAL_INV_DISCARD_INDEX: {
read_digits_into(g->wait_input, sizeof(g->wait_input));
if (IsKeyPressed(KEY_ENTER)) {
int idx = atoi(g->wait_input);
if (idx < 0 || idx >= INVENTORY_SIZE) {
snprintf(g->modal_message, sizeof(g->modal_message),
"Индекс должен быть от 0 до %d!", INVENTORY_SIZE - 1);
g->modal = MODAL_MESSAGE;
} else if (g->hero) {
g->hero->inventory[idx] = 0;
snprintf(g->modal_message, sizeof(g->modal_message),
"Слот %d очищен.", idx + 1);
g->modal = MODAL_MESSAGE;
}
} else if (IsKeyPressed(KEY_ESCAPE)) {
g->modal = MODAL_NONE;
}
break;
}
case MODAL_INV_QUICK_ACCESS_ID: {
read_digits_into(g->wait_input, sizeof(g->wait_input));
if (IsKeyPressed(KEY_ENTER)) {
int id = atoi(g->wait_input);
if (id < 0 || id >= MAX_ITEMS) {
snprintf(g->modal_message, sizeof(g->modal_message),
"ID должен быть от 0 до %d!", MAX_ITEMS - 1);
g->modal = MODAL_MESSAGE;
} else if (g->hero) {
memcpy(g->pending_old_inventory, g->hero->inventory,
sizeof(g->pending_old_inventory));
g->pending_quick_access_id = (uint8_t)id;
g->pending_quick_access_found = false;
int found_idx = -1;
for (int i = 0; i < INVENTORY_SIZE; i++) {
if (g->hero->inventory[i] == (uint8_t)id) {
found_idx = i;
break;
}
}
if (found_idx != -1) {
g->pending_quick_access_found = true;
if (found_idx > 0) {
uint8_t tmp = *(g->hero->inventory);
*(g->hero->inventory) = g->hero->inventory[found_idx];
g->hero->inventory[found_idx] = tmp;
}
}
g->modal = MODAL_INV_QUICK_ACCESS_RESULT;
}
} else if (IsKeyPressed(KEY_ESCAPE)) {
g->modal = MODAL_NONE;
}
break;
}
case MODAL_INV_QUICK_ACCESS_RESULT:
case MODAL_INVENTORY_VIEW:
case MODAL_MESSAGE: {
if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER) ||
IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
g->modal = MODAL_NONE;
}
break;
}
case MODAL_CONFIRM_RECREATE: {
bool click_yes = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
CheckCollisionPointRec(mouse, ui_confirm_yes_rect());
bool click_no  = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
CheckCollisionPointRec(mouse, ui_confirm_no_rect());
if (IsKeyPressed(KEY_Y) || click_yes) {
g->name_input[0] = '\0';
g->modal = MODAL_NAME_INPUT;
} else if (IsKeyPressed(KEY_N) || IsKeyPressed(KEY_ESCAPE) || click_no) {
g->modal = MODAL_NONE;
}
break;
}
case MODAL_PLAYER_CARD: {
bool click_close = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
CheckCollisionPointRec(mouse, ui_card_close_rect());
if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER) || click_close) {
g->modal = MODAL_NONE;
}
break;
}
default:
break;
}
}
int main(void)
{
InitWindow(1000, 800, "Happy Farm");
SetTargetFPS(60);
GameState g;
if (game_state_init(&g) != 0) {
CloseWindow();
return 1;
}
while (!WindowShouldClose())
{
float dt = GetFrameTime();
Vector2 mouse = GetMousePosition();
if (g.adv.active) {
adv_update(&g, dt, mouse);
if (g.adv.active) {
BeginDrawing();
ClearBackground(SKYBLUE);
ui_draw_adventure(&g);
EndDrawing();
}
continue;
}
if (!g.game_started && !g.cam_anim.active &&
IsKeyPressed(KEY_ENTER) && g.modal == MODAL_NONE) {
start_game_animation(&g.camera, &g.cam_anim,
g.layout.farmer_center, g.layout.surface_y);
}
if (g.cam_anim.active) {
if (update_game_animation(&g.camera, &g.cam_anim, dt))
g.game_started = true;
}
bool hovered = world_is_mouse_over_farmer(g.camera, &g.layout);
ui_compute_layout(&g, mouse, hovered);
bool modal_opened_this_frame = false;
if (g.modal == MODAL_NONE && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
handle_menu_click(&g);
if (g.modal != MODAL_NONE) modal_opened_this_frame = true;
}
if (g.modal == MODAL_NONE) {
if (IsKeyPressed(KEY_S)) { do_save_game(&g); modal_opened_this_frame = true; }
if (IsKeyPressed(KEY_L)) { do_load_game(&g); modal_opened_this_frame = true; }
if (IsKeyPressed(KEY_P)) { do_show_stats(&g); modal_opened_this_frame = true; }
}
if (!modal_opened_this_frame)
handle_modal_input(&g, mouse);
if (g.modal != MODAL_NONE) SetMouseCursor(MOUSE_CURSOR_DEFAULT);
else if (hovered || g.hovered_item >= 0 ||
g.hovered_time_item >= 0 || g.hovered_inv_item >= 0)
SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
else
SetMouseCursor(MOUSE_CURSOR_DEFAULT);
BeginDrawing();
ClearBackground(SKYBLUE);
ui_draw_3d(&g, hovered);
if (g.menu_visible && g.modal == MODAL_NONE) ui_draw_menu(&g);
if (g.modal != MODAL_NONE) ui_draw_modal(&g, mouse);
ui_draw_footer(&g);
EndDrawing();
}
if (g.adv.active) adv_cleanup(&g);
game_state_cleanup(&g);
CloseWindow();
return 0;
}