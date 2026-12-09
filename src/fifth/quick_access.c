
#include "quick_access.h"
#include "constants.h"
#include "utils.h"
#include <stdio.h>

void quick_access(Player *p) {
    if (!p) { printf("Нет персонажа!\n"); return; }
    int id;
    int old_inventory[INVENTORY_SIZE];

    for (int i = 0; i < INVENTORY_SIZE; i++) old_inventory[i] = p->inventory[i];

    printf("ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Ошибка ввода\n"); clear_stdin(); return;
    }

    int found = -1;
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        if (p->inventory[i] == id) {
            found = i; break;
        }
    }

    if (found == -1) {
        printf("Предмета нет в инвентаре.\n");
    } else if (found != 0) {
        int tmp = p->inventory[0];
        p->inventory[0] = p->inventory[found];
        p->inventory[found] = tmp;
    }

    printf("%-8s %-8s\n", "ДО", "ПОСЛЕ");
    for (int i = 0; i < INVENTORY_SIZE; i++)
        printf("%-8d %-8d\n", old_inventory[i], p->inventory[i]);
}