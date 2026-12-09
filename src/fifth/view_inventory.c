#include "view_inventory.h"
#include "constants.h"
#include <stdio.h>

void view_inventory(const int *inventory, const char item_names[MAX_ITEMS][MAX_NAME_LEN]){
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        int id = inventory[i];
        printf("Слот %d: [%d] %s\n", i + 1, id, item_names[id]);
    }
}