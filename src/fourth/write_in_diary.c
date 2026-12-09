#include "write_in_diary.h"
#include <stdio.h>
#include "constants.h"

void write_diary(const char *player_name, 
                 int current_day, int current_hour, 
                 const int *inventory, 
                 const char item_names[MAX_ITEMS][MAX_NAME_LEN]) 
{
    FILE *file = fopen("diary.txt", "a");
    
    if (file == NULL) {
        printf("Ошибка: не удалось открыть diary.txt для записи!\n");
        return;
    }

    printf("========================================\n");
    printf("Фермер: %s\n", player_name);
    printf("Время: День %d, %d:00\n", current_day, current_hour);
    printf("Инвентарь:\n");

    for (int i = 0; i < INVENTORY_SIZE; i++) {
        int id = inventory[i];
        printf("  Слот %d: %s\n", i + 1, item_names[id]);
    }
    
    printf("========================================\n\n");
    
    printf("Состояние успешно записано в дневник (diary.txt)!\n");

    fprintf(file, "========================================\n");
    fprintf(file, "Фермер: %s\n", player_name);
    fprintf(file, "Время: День %d, %d:00\n", current_day, current_hour);
    fprintf(file, "Инвентарь:\n");

    for (int i = 0; i < INVENTORY_SIZE; i++) {
        int id = inventory[i];
        fprintf(file, "  Слот %d: %s\n", i + 1, item_names[id]);
    }
    
    fprintf(file, "========================================\n\n");

    fclose(file);
    
    printf("Состояние успешно записано в дневник (diary.txt)!\n");
}