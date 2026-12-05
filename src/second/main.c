#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "constants.h"
#include "utils.h"
#include "look_at_the_clock.h"
#include "skip_time.h"
#include "view_inventory.h"
#include "place_item_in_the_slot.h"
#include "discard_item.h"
#include "quick_access.h"

#ifdef _WIN32
#include <windows.h>
#endif

void start(void) {
    uint16_t current_day  = INITIAL_DAY;
    uint8_t  current_hour = INITIAL_HOUR;
    int      inventory[INVENTORY_SIZE] = {0};

    for (;;) {
        char command;

        printf("Команда: ");
        if (scanf(" %c", &command) != 1) {
            clear_stdin();
            break;
        }

        switch (command) {
            case '0':
                return;
            case '1':
                look_at_the_clock(current_day, current_hour);
                break;
            case '2':
                skip_time(&current_day, &current_hour);
                break;
            case '3':
                view_inventory(inventory);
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
            default:
                printf("Неизвестная команда: '%c'\n", command);
                break;
        }
    }
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    start();

    return 0;
}