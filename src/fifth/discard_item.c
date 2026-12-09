#include "discard_item.h"
#include "constants.h"
#include "utils.h"
#include <stdio.h>

void discard_item(Player *p) {
    if (!p) { printf("Нет персонажа!\n"); return; }
    int index;
    printf("Индекс: ");
    if (scanf("%d", &index) != 1 || index < 0 || index >= INVENTORY_SIZE) {
        printf("Индекс должен быть от 0 до %d!\n", INVENTORY_SIZE - 1);
        clear_stdin(); return;
    }
    p->inventory[index] = 0;
}