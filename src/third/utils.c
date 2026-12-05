#include <stdio.h>
#include "utils.h"

void clear_stdin(void){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}