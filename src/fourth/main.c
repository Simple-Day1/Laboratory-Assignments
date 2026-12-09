#include <stdio.h>
#include <stdbool.h>
#include <string.h>                      
#include "look_at_the_clock.h"
#include "skip_time.h"
#include "view_inventory.h"
#include "place_item_in_the_slot.h"
#include "discard_item.h"
#include "quick_access.h"
#include "ask_name.h"
#include "utils.h"
#include "load_items.h"
#include "search.h"
#include "write_in_diary.h"
#include "decipher_old_records.h"
#include "slippery_ice.h"

#ifdef _WIN32
#include <windows.h>
#endif

void start(void){
    int current_day  = INITIAL_DAY;
    int current_hour = INITIAL_HOUR;
    int inventory[INVENTORY_SIZE] = {0};
    char item_names[MAX_ITEMS][MAX_NAME_LEN];
    char player_name[MAX_NAME_LEN];

    ask_name(player_name);

    load_items("items.txt", item_names);

    do
    {
        char command[10];
        printf("Команда: ");

        if (scanf("%9s", command) != 1) {
            clear_stdin();
            break;
        }

        if (strcmp(command, "10") == 0) {
            run_adventure();
            continue;
        }

        if (strlen(command) == 1) {
            switch (command[0]) {
                case '0':
                    return;

                case '1':
                    look_at_the_clock(current_day, current_hour);
                    break;

                case '2':
                    skip_time(&current_day, &current_hour);
                    break;

                case '3':
                    view_inventory(inventory, item_names);
                    break;

                case '4':
                    place_item_in_the_slot(inventory);
                    break;

                case '5':
                    discard_item(inventory);
                    break;

                case '6':
                    quick_access(inventory);
                    break;

                case '7':
                    search(inventory, item_names);
                    break;

                case '8':
                    write_diary(player_name, current_day, current_hour,
                                inventory, item_names);
                    break;

                case '9':
                    decipher_old_records();
                    break;

                default:
                    printf("Неизвестная команда: '%s'\n", command);
                    break;
            }
        } else {
            printf("Неизвестная команда: '%s'\n", command);
        }
    }
    while (true);
}

int main(void){
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    #endif

    start();

    return 0;
}