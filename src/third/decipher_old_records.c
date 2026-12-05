#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "decipher_old_records.h"

#define MAX_LINE_LEN 1024


const char* find_case_insensitive(const char *haystack, const char *needle) {
    if (!*needle) return haystack;

    for (; *haystack; ++haystack) {
        if (tolower((unsigned char)*haystack) == tolower((unsigned char)*needle)) {
            const char *h = haystack;
            const char *n = needle;
            
            while (*h && *n && tolower((unsigned char)*h) == tolower((unsigned char)*n)) {
                h++;
                n++;
            }
            
            if (!*n) return haystack;
        }
    }
    return NULL;
}

void decipher_old_records(void) {
    char search_word[MAX_LINE_LEN];

    printf("Введите поисковое слово: ");
    if (scanf("%1023s", search_word) != 1) {
        printf("Ошибка ввода\n");
        return;
    }

    FILE *fin = fopen("input.txt", "r");
    if (fin == NULL) {
        printf("Ошибка: не удалось открыть input.txt\n");
        return;
    }

    FILE *fout = fopen("output.txt", "w");
    if (fout == NULL) {
        printf("Ошибка: не удалось открыть output.txt для записи\n");
        fclose(fin);
        return;
    }

    char line[MAX_LINE_LEN];
    char result[MAX_LINE_LEN * 2]; 
    int line_number = 1;
    int found_count = 0;

    while (fgets(line, sizeof(line), fin)) {
        line[strcspn(line, "\n")] = 0;

        char *pos = line;
        char *match;
        int line_modified = 0;

        result[0] = '\0';

        while ((match = (char*)find_case_insensitive(pos, search_word)) != NULL) {
            strncat(result, pos, match - pos);
        
            strcat(result, "[");
            
            strncat(result, match, strlen(search_word));
            
            strcat(result, "]");
            
            pos = match + strlen(search_word);
            line_modified = 1;
        }

        strcat(result, pos);

        if (line_modified) {
            fprintf(fout, "%d. %s\n", line_number, result);
            found_count++;
        }

        line_number++;
    }

    fclose(fin);
    fclose(fout);

    if (found_count > 0) {
        printf("Найдено %d строк(и). Результат сохранён в output.txt\n", found_count);
    } else {
        printf("Совпадений не найдено. output.txt пуст.\n");
    }
}