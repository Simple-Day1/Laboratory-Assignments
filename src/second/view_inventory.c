#include "view_inventory.h"
#include "constants.h"
#include <stdio.h>

void view_inventory(const int inventory[INVENTORY_SIZE]) {
    for (int i = 0; i < INVENTORY_SIZE; i++)
        printf("Слот %d: %d\n", i + 1, inventory[i]);
}