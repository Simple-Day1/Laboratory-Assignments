#include "view_inventory.h"
#include <stdio.h>

void view_inventory(const Player *p, const char item_names[MAX_ITEMS][MAX_NAME_LEN]) {
    if (!p) { printf("Нет персонажа!\n"); return; }
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        printf("Слот %d: [%d] %s\n", i + 1, p->inventory[i], item_names[p->inventory[i]]);
    }
}