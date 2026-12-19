#ifndef UI_COMMON_H
#define UI_COMMON_H

#include "raylib.h"

Font load_cyrillic_font(const char *path, int size);
void draw_text_ru(Font font, const char *text, Vector2 pos, float size, Color col);
float measure_text_ru(Font font, const char *text, float size);

#endif