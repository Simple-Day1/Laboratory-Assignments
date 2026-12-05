#include "view_inventory.h"
#include "constants.h"
#include <stdio.h>
#include "utils.h"


void place_item_in_the_slot(int *inventory){
    int index;
    int id;

    printf("Индекс: ");
    if (scanf("%d", &index) != 1 || index < 0 || index >= INVENTORY_SIZE) {
        printf("Индекс должен быть от 0 до %d!\n", INVENTORY_SIZE - 1);
        clear_stdin();
        return;
    }

    printf("ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Ошибка: нужно целое число\n");
        clear_stdin();
        return;
    }

    inventory[index] = id;
}