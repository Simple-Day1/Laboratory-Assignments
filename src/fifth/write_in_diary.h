#ifndef WRITE_IN_DIARY_H
#define WRITE_IN_DIARY_H

#include "player.h"

void write_diary(const Player *p, int day, int hour, const char item_names[MAX_ITEMS][MAX_NAME_LEN]);

#endif