#include "write_in_diary.h"
#include <stdio.h>
#include "constants.h"

void write_diary(const Player *p, int current_day, int current_hour, const char item_names[MAX_ITEMS][MAX_NAME_LEN]) {
    if (!p) { printf("Нет персонажа!\n"); return; }
    FILE *file = fopen("diary.txt", "a");
    if (file == NULL) {
        printf("Ошибка: не удалось открыть diary.txt для записи!\n");
        return;
    }
    fprintf(file, "========================================\n");
    fprintf(file, "Фермер: %s\n", p->name);
    fprintf(file, "Время: День %d, %d:00\n", current_day, current_hour);
    fprintf(file, "Инвентарь:\n");
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        fprintf(file, "  Слот %d: %s\n", i + 1, item_names[p->inventory[i]]);
    }
    fprintf(file, "========================================\n\n");
    fclose(file);
    printf("Состояние успешно записано в дневник (diary.txt)!\n");
}