#ifndef UTILS_H
#define UTILS_H

#include "constants.h"

void clear_stdin(void);
void clear_screen(void);
void wait_for_enter(void);
void load_items(const char *filename, char item_names[MAX_ITEMS][MAX_NAME_LEN]);
void skip_time(int *current_day, int *current_hour);

#endif