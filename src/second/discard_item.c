#include "discard_item.h"
#include "constants.h"
#include "utils.h"
#include <stdio.h>

void discard_item(int *inventory) {
    unsigned index;

    printf("Индекс: ");
    if (scanf("%u", &index) != 1 || index >= INVENTORY_SIZE) {
        printf("Индекс должен быть от 0 до %d!\n", INVENTORY_SIZE - 1);
        clear_stdin();
        return;
    }

    inventory[index] = 0;
}