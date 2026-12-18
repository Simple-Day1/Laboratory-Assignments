#ifndef LOAD_H
#define LOAD_H

#include "player.h"

void load(const char *path, Player **hero, int *current_day, int *current_hour,
          const char item_names[MAX_ITEMS][MAX_NAME_LEN]);

#endif
