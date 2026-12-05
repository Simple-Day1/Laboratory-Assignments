#include "skip_time.h"
#include "constants.h"
#include "utils.h"
#include <stdio.h>

void skip_time(uint16_t *current_day, uint8_t *current_hour) {
    unsigned count_of_hours;

    printf("Сколько времени вы хотите проработать: ");

    if (scanf("%u", &count_of_hours) != 1) {
        printf("Ошибка: нужно целое число\n");
        clear_stdin();
        return;
    }

    unsigned total = (unsigned)*current_hour + count_of_hours;
    *current_day  += (uint16_t)(total / HOURS_PER_DAY);
    *current_hour  = (uint8_t)(total % HOURS_PER_DAY);
}