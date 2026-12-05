#include "place_item_in_the_slot.h"
#include "constants.h"
#include "utils.h"
#include <stdio.h>

void place_item_in_the_slot(int *inventory) {
    unsigned index, id;

    printf("Индекс: ");
    if (scanf("%u", &index) != 1 || index >= INVENTORY_SIZE) {
        printf("Индекс должен быть от 0 до %d!\n", INVENTORY_SIZE - 1);
        clear_stdin();
        return;
    }

    printf("ID: ");
    if (scanf("%u", &id) != 1) {
        printf("Ошибка: нужно целое число\n");
        clear_stdin();
        return;
    }

    inventory[index] = (int)id;
}