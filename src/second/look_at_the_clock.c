#include "look_at_the_clock.h"
#include <stdio.h>

void look_at_the_clock(uint16_t current_day, uint8_t current_hour) {
    printf("Текущее время: День %hu, %hhu:00\n", current_day, current_hour);
}