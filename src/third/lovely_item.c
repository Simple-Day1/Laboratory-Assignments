#include "lovely_item.h"
#include "constants.h"
#include <stdio.h>
#include "utils.h"

void lovely_item(int *inventory){
    int counters[INVENTORY_SIZE] = {0};

    for (int i = 0; i < INVENTORY_SIZE; i++) {
        int item = inventory[i];
        int counter = 0;

        for (int j = 0; j < INVENTORY_SIZE; j++) {
            if (inventory[j] == item && inventory[j] != 0)
                counter += 1;
        }

        counters[i] = counter;
    }

    int max_val = counters[0];
    int max_idx = 0;

    for (int i = 1; i < INVENTORY_SIZE; i++) {
        if (counters[i] > max_val) {
            max_val = counters[i];
            max_idx = i;
        }
    }

    if (max_val == 0) {
        printf("Инвентарь пуст\n");
        return;
    }

    printf("ID: %d, количество занимаемых слотов: %d\n",
           inventory[max_idx], max_val);
}