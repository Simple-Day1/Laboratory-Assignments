#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"
#include "constants.h"

void clear_stdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    printf("\033[H\033[J");
#endif
}

void wait_for_enter(void) {
    printf("Нажмите Enter для продолжения...");
    clear_stdin();
    getchar();
}

void load_items(const char *filename, char item_names[MAX_ITEMS][MAX_NAME_LEN]) {
    const char *default_names[MAX_ITEMS] = {
        "Пусто", "Дерево", "Камень", "Семена_пшеницы", "Железная_руда", 
        "Уголь", "Земля", "Песок", "Вода", "Алмаз"
    };
    for (int i = 0; i < MAX_ITEMS; i++) {
        strncpy(item_names[i], default_names[i], MAX_NAME_LEN - 1);
        item_names[i][MAX_NAME_LEN - 1] = '\0';
    }
    FILE *f = fopen(filename, "r");
    if (!f) return;
    int id;
    char name[MAX_NAME_LEN];
    while (fscanf(f, "%d %31s", &id, name) == 2) {
        if (id >= 0 && id < MAX_ITEMS) {
            strncpy(item_names[id], name, MAX_NAME_LEN - 1);
            item_names[id][MAX_NAME_LEN - 1] = '\0';
        }
    }
    fclose(f);
}

void skip_time(int *current_day, int *current_hour) {
    int hours;
    printf("Сколько часов ждать? (нельзя пройти рубеж 02:00): ");
    if (scanf("%d", &hours) != 1 || hours < 1) {
        printf("Ошибка ввода.\n"); clear_stdin(); return;
    }

    for (int i = 0; i < hours; i++) {
        if (*current_hour == NIGHT_HOUR) {
            printf("Вы не можете ждать дальше, наступило 02:00!\n");
            return;
        }
        *current_hour += 1;
        if (*current_hour >= HOURS_PER_DAY) {
            *current_hour = 0;
            *current_day += 1;
        }
    }
    printf("Время обновлено: День %d, %02d:00\n", *current_day, *current_hour);
}