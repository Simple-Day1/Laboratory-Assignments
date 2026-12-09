#ifndef WRITE_IN_DIARY_H
#define WRITE_IN_DIARY_H

#include "constants.h"

void write_diary(const char *player_name, int current_day, int current_hour, const int *inventory, const char item_names[MAX_ITEMS][MAX_NAME_LEN]);

#endif