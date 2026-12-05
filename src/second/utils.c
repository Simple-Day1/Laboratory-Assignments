#include "utils.h"
#include <stdio.h>

void clear_stdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}