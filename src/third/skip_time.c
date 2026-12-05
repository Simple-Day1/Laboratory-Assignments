#include "skip_time.h"
#include "constants.h"
#include <stdio.h>
#include "utils.h"

void skip_time(int *current_day, int *current_hour){
    int count_of_hours;

    printf("Сколько времени вы хотите проработать: ");
    if (scanf("%d", &count_of_hours) != 1) {
        printf("Ошибка: нужно целое число\n");
        clear_stdin();
        return;
    }

    if (count_of_hours < 0) {
        printf("Количество часов не может быть отрицательным\n");
        return;
    }

    *current_hour += count_of_hours;
    *current_day  += *current_hour / HOURS_PER_DAY;
    *current_hour  = *current_hour % HOURS_PER_DAY;
}