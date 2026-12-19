#ifndef SAVE_H
#define SAVE_H

#include "player.h"

void save(const Player *player, int current_day, int current_hour,  const char item_names[MAX_ITEMS][MAX_NAME_LEN]);

#endif