#include "place_item_in_the_slot.h"
#include "constants.h"
#include "utils.h"
#include <stdio.h>

void place_item_in_the_slot(Player *p) {
    if (!p) { printf("Нет персонажа!\n"); return; }
    int index, id;
    printf("Индекс: ");
    if (scanf("%d", &index) != 1 || index < 0 || index >= INVENTORY_SIZE) {
        printf("Индекс должен быть от 0 до %d!\n", INVENTORY_SIZE - 1);
        clear_stdin(); return;
    }
    printf("ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Ошибка: нужно целое число\n");
        clear_stdin(); return;
    }
    p->inventory[index] = id;
}