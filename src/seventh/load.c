#include "load.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "constants.h"
#include "utils.h"

void load(const char *path, Player **hero, int *current_day, int *current_hour,
          const char item_names[MAX_ITEMS][MAX_NAME_LEN])
{
    FILE *file = fopen(path, "r");
    if (!file) {
        printf("Файл сохранения %s не найден!\n", path);
        return;
    }

    Player *p = (Player*)malloc(sizeof(Player));
    if (!p) {
        printf("Ошибка выделения памяти!\n");
        fclose(file);
        return;
    }
    memset(p, 0, sizeof(*p));

    char line[256];

    fgets(line, sizeof(line), file);

    if (fgets(line, sizeof(line), file))
        sscanf(line, "Фермер: %31s", p->name);

    if (fgets(line, sizeof(line), file))
        sscanf(line, "Время: День %d, %d:00", current_day, current_hour);

    if (fgets(line, sizeof(line), file)) sscanf(line, "HP: %d", &p->hp);
    if (fgets(line, sizeof(line), file)) sscanf(line, "Максимальное HP: %d", &p->max_hp);
    if (fgets(line, sizeof(line), file)) sscanf(line, "Выносливость: %d", &p->stamina);
    if (fgets(line, sizeof(line), file)) sscanf(line, "Максимальная выносливость: %d", &p->max_stamina);
    if (fgets(line, sizeof(line), file)) sscanf(line, "Золото: %d", &p->gold);
    if (fgets(line, sizeof(line), file)) sscanf(line, "Атака: %d", &p->attack);
    if (fgets(line, sizeof(line), file)) sscanf(line, "Защита: %d", &p->defence);

    fgets(line, sizeof(line), file);  
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        if (!fgets(line, sizeof(line), file)) break;
        char item_name[MAX_NAME_LEN] = {0};
        if (sscanf(line, "  Слот %*d: %31s", item_name) == 1) {
            int id = 0;
            for (int k = 0; k < MAX_ITEMS; k++) {
                if (strcmp(item_name, item_names[k]) == 0) {
                    id = k;
                    break;
                }
            }
            p->inventory[i] = (uint8_t)id;
        }
    }

    if (fgets(line, sizeof(line), file))
        sscanf(line, "Общее количество сделанных шагов в походах: %d", &p->player_stats.number_of_steps);
    if (fgets(line, sizeof(line), file))
        sscanf(line, "Количество добытых ресурсов: %d", &p->player_stats.quantity_of_extracted_resources);
    if (fgets(line, sizeof(line), file))
        sscanf(line, "Количество собранных аптечек: %d", &p->player_stats.number_of_collected_first_aid_kits);
    if (fgets(line, sizeof(line), file))
        sscanf(line, "Количество побеждённых противников: %d", &p->player_stats.number_of_defeated_opponents);
    if (fgets(line, sizeof(line), file))
        sscanf(line, "Максимальный достигнутый этаж: %d", &p->player_stats.maximum_reached_floor);
    if (fgets(line, sizeof(line), file))
        sscanf(line, "Максимальный нанесённый урон за один удар: %d", &p->player_stats.maximum_damage_dealt_in_a_single_hit);
    if (fgets(line, sizeof(line), file))
        sscanf(line, "Максимальный полученный урон за один удар: %d", &p->player_stats.maximum_damage_received_in_a_single_hit);
    if (fgets(line, sizeof(line), file))
        sscanf(line, "Минимальное реальное время (в секундах), потраченное на прохождение этажа: %d",
               &p->player_stats.minimum_real_time_spent_completing_a_level);
    if (fgets(line, sizeof(line), file))
        sscanf(line, "Суммарное реальное время (в секундах/минутах), проведённое в игре за этого персонажа: %d",
               &p->player_stats.total_real_time_spent_playing_as_this_character);

    fclose(file);

    if (*hero) free_player(*hero);
    *hero = p;

    printf("Игра загружена. Персонаж: %s, HP %d/%d\n", p->name, p->hp, p->max_hp);
}
