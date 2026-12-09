#include <stdlib.h>    
#include <stdio.h>
#include "utils.h"

void clear_stdin(void){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    printf("\033[H\033[J");
#endif
}

void wait_for_enter(void) {
    printf("Нажмите Enter для продолжения...");
    clear_stdin();
    getchar();
}