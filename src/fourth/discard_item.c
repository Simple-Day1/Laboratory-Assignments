#include "discard_item.h"
#include "constants.h"
#include <stdio.h>
#include "utils.h"

void discard_item(int *inventory){
    int index;

    printf("Индекс: ");
    if (scanf("%d", &index) != 1 || index < 0 || index >= INVENTORY_SIZE) {
        printf("Индекс должен быть от 0 до %d!\n", INVENTORY_SIZE - 1);
        clear_stdin();
        return;
    }

    inventory[index] = 0;
}