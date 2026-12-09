#include "search.h"
#include "constants.h"
#include <stdio.h>
#include <string.h> 
#include "utils.h"

void search(const int *inventory, const char item_names[MAX_ITEMS][MAX_NAME_LEN]){
    char search_name[MAX_NAME_LEN];
    
    printf("Введите название предмета для поиска: ");
    if (scanf("%31s", search_name) != 1) {
        printf("Ошибка ввода\n");
        clear_stdin();
        return;
    }

    int target_id = -1; 
    
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(search_name, item_names[i]) == 0) {
            target_id = i; 
            break;         
        }
    }

    if (target_id == -1) {
        printf("Предмета с названием '%s' нет в каталоге.\n", search_name);
        return;
    }

    int found = 0; 
    printf("Предмет '%s' (ID: %d) находится в слотах: ", search_name, target_id);

    for (int i = 0; i < INVENTORY_SIZE; i++) {
        if (inventory[i] == target_id) {
            printf("%d ", i + 1); 
            found = 1;           
        }
    }

    printf("\n"); 

    if (!found) {
        printf("Но в инвентаре сейчас нет ни одного '%s'.\n", search_name);
    }
}