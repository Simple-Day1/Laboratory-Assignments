#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "player.h"
#include "utils.h"

Player* create_player(Player *existing_player) {
    if (existing_player != NULL) {
        printf("Персонаж уже существует. Удалить его и создать нового? (y/n): ");
        char ans;
        scanf(" %c", &ans);
        if (ans != 'y' && ans != 'Y') return existing_player;
        free_player(existing_player);
    }

    Player *p = (Player*)malloc(sizeof(Player));
    if (!p) {
        printf("Ошибка выделения памяти!\n");
        return NULL;
    }

    printf("Введите имя героя: ");
    if (scanf("%31s", p->name) != 1) {
        p->name[0] = '\0';
        clear_stdin();
    }

    printf("Выберите профессию:\n0 - Фермер (Баланс)\n1 - Лесоруб (+HP)\n2 - Шахтер (Макс. HP)\n3 - Разведчик (+Выносливость)\n> ");
    int prof;
    if (scanf("%d", &prof) != 1 || prof < 0 || prof > 3) {
        prof = 0;
        clear_stdin();
    }
    p->profession = (Profession)prof;

    switch (p->profession) {
        case PROF_FARMER:     p->max_hp = 100; p->max_stamina = 100; break;
        case PROF_LUMBERJACK: p->max_hp = 120; p->max_stamina = 80;  break;
        case PROF_MINER:      p->max_hp = 150; p->max_stamina = 50;  break;
        case PROF_SCOUT:      p->max_hp = 80;  p->max_stamina = 120; break;
        default:              p->max_hp = 100; p->max_stamina = 100; break;
    }

    p->hp = p->max_hp;
    p->stamina = p->max_stamina;
    p->gold = 0;
    p->x = 0;
    p->y = 0;
    memset(p->inventory, 0, sizeof(p->inventory));

    printf("Персонаж %s успешно создан!\n", p->name);
    return p;
}

void free_player(Player *p) {
    if (p) {
        printf("Память структуры по адресу %p освобождена\n", (void*)p);
        free(p);
    }
}

void print_player_card(const Player *p, int day, int hour, char item_names[MAX_ITEMS][MAX_NAME_LEN]) {
    if (!p) {
        printf("Сначала создайте персонажа!\n");
        return;
    }
    printf("--- Карточка героя ---\n");
    printf("Имя: %s\n", p->name);
    printf("HP: %d/%d | Выносливость: %d/%d | Золото: %d\n", p->hp, p->max_hp, p->stamina, p->max_stamina, p->gold);
    printf("Время: День %d, %02d:00\n", day, hour);
    printf("Инвентарь:\n");
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        printf("  Слот %d: [%d] %s\n", i + 1, p->inventory[i], item_names[p->inventory[i]]);
    }
}

void sleep_and_restore(int *current_day, int *current_hour, Player *p) {
    if (!p) { printf("Нет персонажа!\n"); return; }
    *current_day += 1;
    *current_hour = SLEEP_HOUR;
    p->hp = p->max_hp;
    p->stamina = p->max_stamina;
    printf("Вы отлично выспались! Наступил День %d, %d:00\n", *current_day, *current_hour);
    printf("Здоровье и выносливость полностью восстановлены.\n");
}