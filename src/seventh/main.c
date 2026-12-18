#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "constants.h"
#include "utils.h"
#include "player.h"
#include "map.h"
#include "view_inventory.h"
#include "place_item_in_the_slot.h"
#include "discard_item.h"
#include "quick_access.h"
#include "search.h"
#include "write_in_diary.h"
#include "decipher_old_records.h"
#include "stats.h"
#include "save.h"
#include "load.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char *argv[]){
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    #endif

    Player *hero = NULL;
    int current_day = INITIAL_DAY;
    int current_hour = INITIAL_HOUR;
    char item_names[MAX_ITEMS][MAX_NAME_LEN];
    load_items("items.txt", item_names);

    if (argc > 1){
        load(argv[1], &hero, &current_day, &current_hour, item_names);
    }

    while (true) {
        printf("\n=== ВЕСЁЛЫЙ ФЕРМЕР ===\n");
        printf("1. Создать / Пересоздать персонажа\n");
        printf("2. Карточка персонажа\n");
        printf("3. Время (Посмотреть / Подождать / Поспать)\n");
        printf("4. Инвентарь (Управление)\n");
        printf("5. Поиск предмета\n");
        printf("6. Запись в дневник\n");
        printf("7. Энциклопедия (Поиск статей)\n");
        printf("10. Отправиться в приключение\n");
        printf("11. Вывести статистику игрока\n");
        printf("S. Сохранить состояние игры\n");
        printf("L. Загрузить состояние игры\n");
        printf("P. Показать статистику игрока\n");
        printf("0. Выход\n");
        printf("Команда: ");

        char cmd[10];
        if (scanf("%9s", cmd) != 1) {
            clear_stdin();
            continue;
        }

        if (strcmp(cmd, "10") == 0) {
            run_adventure(hero, &current_day, &current_hour);
            continue;
        }
        if (strcmp(cmd, "11") == 0) {
            print_stats(hero);
            continue;
        }

        switch (cmd[0]) {
            case '0':
                if (hero) free_player(hero);
                printf("Выход из программы.\n");
                return 0;

            case '1':
                hero = create_player(hero);
                break;

            case '2':
                print_player_card(hero, current_day, current_hour, item_names);
                break;

            case '3': {
                printf("1 - Посмотреть время\n2 - Подождать\n3 - Лечь спать\n> ");
                int t_choice;
                if (scanf("%d", &t_choice) == 1) {
                    if (t_choice == 1) printf("Текущее время: День %d, %02d:00\n", current_day, current_hour);
                    else if (t_choice == 2) skip_time(&current_day, &current_hour);
                    else if (t_choice == 3) sleep_and_restore(&current_day, &current_hour, hero);
                }
                clear_stdin();
                break;
            }

            case '4': {
                if (!hero) { printf("Сначала создайте персонажа!\n"); break; }
                printf("1 - Просмотр\n2 - Положить\n3 - Выбросить\n4 - Быстрый доступ\n> ");
                int inv_choice;
                if (scanf("%d", &inv_choice) == 1) {
                    if (inv_choice == 1) view_inventory(hero, item_names);
                    else if (inv_choice == 2) place_item_in_the_slot(hero);
                    else if (inv_choice == 3) discard_item(hero);
                    else if (inv_choice == 4) quick_access(hero);
                }
                clear_stdin();
                break;
            }

            case '5':
                search(hero, item_names);
                break;

            case '6':
                write_diary(hero, current_day, current_hour, item_names);
                break;

            case '7':
                decipher_old_records();
                break;

            case 'S':
            case 's':
                save(hero, current_day, current_hour, item_names);
                break;

            case 'L':
            case 'l':
                load(SAVE_PATH, &hero, &current_day, &current_hour, item_names);
                break;

            case 'P':
            case 'p':
                print_stats(hero);
                break;

            default:
                printf("Неизвестная команда.\n");
                break;
        }
    }
    return 0;
}
