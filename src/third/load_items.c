#include <stdio.h>
#include <string.h>
#include "load_items.h"
#include "constants.h"

static const char *default_names[MAX_ITEMS] = {
    "Пусто",
    "Дерево",
    "Камень",
    "Семена_пшеницы",
    "Железная_руда",
    "Уголь",
    "Земля",
    "Песок",
    "Вода",
    "Алмаз"
};

int load_items(const char *filename, char item_names[MAX_ITEMS][MAX_NAME_LEN])
{
    for (int i = 0; i < MAX_ITEMS; i++) {
        strncpy(item_names[i], default_names[i], MAX_NAME_LEN - 1);
        item_names[i][MAX_NAME_LEN - 1] = '\0';
    }

    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("[Внимание] Файл %s не найден. Используются названия по умолчанию.\n", filename);
        return 0;
    }

    int id;
    char name[MAX_NAME_LEN];
    int loaded_count = 0;

    while (fscanf(f, "%d %31s", &id, name) == 2) {
        if (id >= 0 && id < MAX_ITEMS) {
            strncpy(item_names[id], name, MAX_NAME_LEN - 1);
            item_names[id][MAX_NAME_LEN - 1] = '\0';
            loaded_count++;
        }
    }

    fclose(f);
    
    if (loaded_count == 0) {
        printf("[Внимание] Файл %s пуст или имеет неверный формат. Используются значения по умолчанию.\n", filename);
        return 0;
    }

    return 1;
}