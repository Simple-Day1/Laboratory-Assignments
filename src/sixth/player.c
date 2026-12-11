#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "player.h"
#include "utils.h"

static void init_relic(Player *p) {
    p->has_relic = 0;
    p->active_relic.effect = RELIC_NONE;
    strncpy(p->active_relic.name, "Нет", MAX_NAME_LEN - 1);
    p->active_relic.name[MAX_NAME_LEN - 1] = '\0';
}

const char* relic_name(RelicEffect effect) {
    switch (effect) {
        case RELIC_RING_GREED:  return "Кольцо жадности";
        case RELIC_BOOTS_SPEED: return "Сапоги-скороходы";
        case RELIC_TROLL_STONE: return "Камень тролля";
        case RELIC_NONE:
        default:                return "Нет";
    }
}

static void fill_relic(Relic *r, RelicEffect effect) {
    r->effect = effect;
    strncpy(r->name, relic_name(effect), MAX_NAME_LEN - 1);
    r->name[MAX_NAME_LEN - 1] = '\0';
}

Relic create_random_relic(void) {
    Relic r;
    int v = rand() % 3;

    switch (v) {
        case 0:  fill_relic(&r, RELIC_RING_GREED);  break;
        case 1:  fill_relic(&r, RELIC_BOOTS_SPEED); break;
        default: fill_relic(&r, RELIC_TROLL_STONE); break;
    }
    return r;
}

void give_or_sell_relic(Player *p, Relic found) {
    if (!p) return;

    printf("Найдена реликвия: %s\n", found.name);
    printf("1 - Надеть\n2 - Продать за 25 золота\n> ");

    int choice;
    if (scanf("%d", &choice) != 1) {
        clear_stdin();
        choice = 2;
    }

    if (choice == 1) {
        if (p->has_relic) {
            printf("Старый амулет \"%s\" пропадает.\n", p->active_relic.name);
        }
        p->active_relic = found;
        p->has_relic = 1;
        printf("Вы надели: %s\n", p->active_relic.name);
    } else {
        p->gold += 25;
        printf("Вы продали реликвию за 25 золота. Теперь золота: %d\n", p->gold);
    }
}

int relic_step_stamina_cost(const Player *p) {
    if (p && p->has_relic && p->active_relic.effect == RELIC_RING_GREED)
        return 2;
    return 1;
}

int relic_floor_stamina_cost(const Player *p) {
    if (p && p->has_relic && p->active_relic.effect == RELIC_BOOTS_SPEED)
        return 1;
    return 5;
}

int relic_floor_gold_multiplier(const Player *p) {
    if (p && p->has_relic && p->active_relic.effect == RELIC_RING_GREED)
        return 2;
    return 1;
}

int relic_hp_per_step(const Player *p) {
    if (p && p->has_relic && p->active_relic.effect == RELIC_TROLL_STONE)
        return 1;
    return 0;
}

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

    
    p->max_hp = 100;
    p->max_stamina = 100;

    p->hp = p->max_hp;
    p->stamina = p->max_stamina;
    p->gold = 0;
    p->attack = BASE_ATTACK;
    p->defence = BASE_DEFENCE;
    p->x = 0;
    p->y = 0;
    memset(p->inventory, 0, sizeof(p->inventory));

    init_relic(p);

    printf("Персонаж %s успешно создан!\n", p->name);
    return p;
}

void free_player(Player *p) {
    if (p) {
        printf("Память структуры по адресу %p освобождена\n", (void*)p);
        free(p);
    }
}

void print_player_card(const Player *p, int day, int hour,
                       char item_names[MAX_ITEMS][MAX_NAME_LEN]) {
    if (!p) {
        printf("Сначала создайте персонажа!\n");
        return;
    }

    printf("--- Карточка героя ---\n");
    printf("Имя: %s\n", p->name);
    printf("HP: %d/%d | Выносливость: %d/%d | Золото: %d\n",
           p->hp, p->max_hp, p->stamina, p->max_stamina, p->gold);
    printf("Время: День %d, %02d:00\n", day, hour);

    if (p->has_relic) {
        printf("Активная реликвия: %s\n", p->active_relic.name);
    } else {
        printf("Активная реликвия: Нет\n");
    }

    printf("Инвентарь:\n");
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        printf("  Слот %d: [%d] %s\n",
               i + 1, p->inventory[i], item_names[p->inventory[i]]);
    }
}

void sleep_and_restore(int *current_day, int *current_hour, Player *p) {
    if (!p) {
        printf("Нет персонажа!\n");
        return;
    }

    *current_day += 1;
    *current_hour = SLEEP_HOUR;
    p->hp = p->max_hp;
    p->stamina = p->max_stamina;

    printf("Вы отлично выспались! Наступил День %d, %d:00\n",
           *current_day, *current_hour);
    printf("Здоровье и выносливость полностью восстановлены.\n");
}