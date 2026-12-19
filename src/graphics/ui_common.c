#include "ui_common.h"
#include <stdio.h>

Font load_cyrillic_font(const char *path, int size)
{
    int codepoints[256];
    int count = 0;

    for (int c = 32; c <= 126; c++) codepoints[count++] = c;
    for (int c = 1024; c <= 1105; c++) codepoints[count++] = c;

    if (FileExists(path)) {
        Font f = LoadFontEx(path, size, codepoints, count);
        SetTextureFilter(f.texture, TEXTURE_FILTER_BILINEAR);
        return f;
    }

    const char *fallbacks[] = {
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/consola.ttf",
        "C:/Windows/Fonts/segoeui.ttf"
    };
    for (int i = 0; i < 3; i++) {
        if (FileExists(fallbacks[i])) {
            Font f = LoadFontEx(fallbacks[i], size, codepoints, count);
            SetTextureFilter(f.texture, TEXTURE_FILTER_BILINEAR);
            return f;
        }
    }

    printf("WARNING: TTF font not found, Cyrillic will not render!\n");
    return GetFontDefault();
}

void draw_text_ru(Font font, const char *text, Vector2 pos, float size, Color col)
{
    DrawTextEx(font, text, pos, size, 1.0f, col);
}

float measure_text_ru(Font font, const char *text, float size)
{
    return MeasureTextEx(font, text, size, 1.0f).x;
}