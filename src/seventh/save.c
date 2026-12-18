#include "save.h"
#include <stdio.h>
#include "constants.h"

void save(const Player *player, int current_day, int current_hour,  const char item_names[MAX_ITEMS][MAX_NAME_LEN]){
    if (!player) { printf("Нет персонажа!\n"); return; }
    FILE *file = fopen("save.txt", "w");
    if (file == NULL) {
        printf("Ошибка: не удалось открыть save.txt для записи!\n");
        return;
    }
    fprintf(file, "========================================\n");
    fprintf(file, "Фермер: %s\n", player->name);
    fprintf(file, "Время: День %d, %d:00\n", current_day, current_hour);
    fprintf(file, "HP: %d\n", player->hp);
    fprintf(file, "Максимальное HP: %d\n", player->max_hp);
    fprintf(file, "Выносливость: %d\n", player->stamina);
    fprintf(file, "Максимальная выносливость: %d\n", player->max_stamina);
    fprintf(file, "Золото: %d\n", player->gold);
    fprintf(file, "Атака: %d\n", player->attack);
    fprintf(file, "Защита: %d\n", player->defence);
    fprintf(file, "Инвентарь:\n");

    for (int i = 0; i < INVENTORY_SIZE; i++) {
        fprintf(file, "  Слот %d: %s\n", i + 1, item_names[player->inventory[i]]);
    }

    fprintf(file, "Общее количество сделанных шагов в походах: %d.\n", player->player_stats.number_of_steps);
    fprintf(file, "Количество добытых ресурсов: %d.\n", player->player_stats.quantity_of_extracted_resources);
    fprintf(file, "Количество собранных аптечек: %d.\n", player->player_stats.number_of_collected_first_aid_kits);
    fprintf(file, "Количество побеждённых противников: %d.\n", player->player_stats.number_of_defeated_opponents);
    fprintf(file, "Максимальный достигнутый этаж: %d.\n", player->player_stats.maximum_reached_floor);
    fprintf(file, "Максимальный нанесённый урон за один удар: %d.\n", player->player_stats.maximum_damage_dealt_in_a_single_hit);
    fprintf(file, "Максимальный полученный урон за один удар: %d.\n", player->player_stats.maximum_damage_received_in_a_single_hit);
    fprintf(file, "Минимальное реальное время (в секундах), потраченное на прохождение этажа: %d.\n", player->player_stats.minimum_real_time_spent_completing_a_level);
    fprintf(file, "Суммарное реальное время (в секундах/минутах), проведённое в игре за этого персонажа: %d.\n", player->player_stats.total_real_time_spent_playing_as_this_character);
    fprintf(file, "========================================\n\n");
    fclose(file);
    printf("Состояние успешно сохранено (save.txt)!\n");
}
