#include "game_ui.h"
#include "domain/constants.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

#define MENU_ITEM_H     28
#define MENU_HEADER_H   44
#define MENU_PAD        12
#define MENU_PANEL_W    430
#define SUBMENU_W       240

static const Color COL_PANEL_BORDER = { 40, 22, 12, 245 };
static const Color COL_PANEL_FILL   = { 90, 50, 25, 245 };
static const Color COL_ITEM_HOVER   = { 125, 72, 36, 255 };
static const Color COL_TEXT         = { 235, 220, 200, 255 };
static const Color COL_TEXT_DIM     = { 190, 170, 150, 255 };

static const char *PROMPT_TEXT = "Press ENTER to start";

static const char *menu_items[MENU_ITEM_COUNT] = {
    "1. Создать / Пересоздать персонажа",
    "2. Карточка персонажа",
    "3. Время (Посмотреть / Подождать / Поспать)",
    "4. Инвентарь (Управление)",
    "5. Поиск предмета",
    "6. Запись в дневник",
    "7. Энциклопедия (Поиск статей)",
    "8. Отправиться в приключение",
    "9. Сохранить состояние игры (или S)",
    "10. Загрузить состояние игры (или L)",
    "11. Вывести статистику игрока (или P)"
};

static const char *time_items[TIME_ITEM_COUNT] = {
    "1. Посмотреть время",
    "2. Подождать",
    "3. Лечь спать"
};

static const char *inv_items[INV_ITEM_COUNT] = {
    "1. Просмотр",
    "2. Положить предмет",
    "3. Выбросить предмет",
    "4. Быстрый доступ"
};

static int player_card_height(void)
{
    int line_h = 22;
    int card_pad = 20;
    int header_h = 40;
    int lines = 1 + 2 + 1 + 1 + 1 + 1 + INVENTORY_SIZE + 1 + 1 + 9;
    return header_h + lines * line_h + card_pad * 2 + 60;
}

Rectangle ui_confirm_yes_rect(void)
{
    int mw = 560, mh = 160;
    int mx = (GetScreenWidth() - mw) / 2;
    int my = (GetScreenHeight() - mh) / 2;
    return (Rectangle){ mx + 20, my + 100, 160, 40 };
}

Rectangle ui_confirm_no_rect(void)
{
    int mw = 560, mh = 160;
    int mx = (GetScreenWidth() - mw) / 2;
    int my = (GetScreenHeight() - mh) / 2;
    return (Rectangle){ mx + mw - 180, my + 100, 160, 40 };
}

Rectangle ui_card_close_rect(void)
{
    int mw = 620;
    int mh = player_card_height();
    int mx = (GetScreenWidth() - mw) / 2;
    int my = (GetScreenHeight() - mh) / 2;
    if (my < 10) my = 10;
    return (Rectangle){ mx + mw - 180, my + mh - 50, 160, 36 };
}

void ui_compute_layout(GameState *g, Vector2 mouse, bool hovered)
{
    Vector2 farmer_screen = GetWorldToScreen(g->layout.farmer_center, g->camera);

    int panel_h = MENU_HEADER_H + MENU_ITEM_COUNT * MENU_ITEM_H + MENU_PAD * 2;

    int px = (int)farmer_screen.x + 70;
    if (px + MENU_PANEL_W > GetScreenWidth() - 10) px = (int)farmer_screen.x - MENU_PANEL_W - 70;
    if (px < 10) px = 10;

    int py = (int)farmer_screen.y - panel_h / 2;
    if (py < 10) py = 10;
    if (py + panel_h > GetScreenHeight() - 10) py = GetScreenHeight() - panel_h - 10;

    Rectangle main_rect = { (float)px, (float)py, (float)MENU_PANEL_W, (float)panel_h };

    int sub_count = 0;
    if (g->time_submenu_open) sub_count = TIME_ITEM_COUNT;
    else if (g->inv_submenu_open) sub_count = INV_ITEM_COUNT;

    int sub_h = (sub_count > 0) ? (sub_count * MENU_ITEM_H + MENU_PAD * 2) : 0;
    Rectangle sub_rect = { (float)(px + MENU_PANEL_W + 8), (float)py, (float)SUBMENU_W, (float)sub_h };
    if (sub_rect.x + sub_rect.width > GetScreenWidth() - 10)
        sub_rect.x = (float)(px - SUBMENU_W - 8);

    bool mouse_in_main = CheckCollisionPointRec(mouse, main_rect);
    bool mouse_in_sub  = (g->time_submenu_open || g->inv_submenu_open) &&
                         CheckCollisionPointRec(mouse, sub_rect);

    if (g->modal == MODAL_NONE) {
        if (hovered) {
            g->menu_visible = true;
            if (!mouse_in_main && !mouse_in_sub)
                g->menu_anchor = (Vector2){ (float)px, (float)py };
        } else if (!mouse_in_main && !mouse_in_sub) {
            g->menu_visible = false;
            g->time_submenu_open = false;
            g->inv_submenu_open = false;
        }
    }

    if (g->menu_visible) {
        main_rect.x = g->menu_anchor.x;
        main_rect.y = g->menu_anchor.y;

        sub_rect = (Rectangle){ main_rect.x + MENU_PANEL_W + 8, main_rect.y,
                                (float)SUBMENU_W, (float)sub_h };
        if (sub_rect.x + sub_rect.width > GetScreenWidth() - 10)
            sub_rect.x = main_rect.x - SUBMENU_W - 8;

        mouse_in_main = CheckCollisionPointRec(mouse, main_rect);
        mouse_in_sub  = (g->time_submenu_open || g->inv_submenu_open) &&
                        CheckCollisionPointRec(mouse, sub_rect);
    }

    g->main_rect = main_rect;
    g->sub_rect  = sub_rect;
    g->hovered_item = -1;
    g->hovered_time_item = -1;
    g->hovered_inv_item = -1;

    if (g->modal == MODAL_NONE) {
        if (g->menu_visible && mouse_in_main) {
            float local_y = mouse.y - (main_rect.y + MENU_PAD + MENU_HEADER_H);
            if (local_y >= 0) {
                int idx = (int)(local_y / MENU_ITEM_H);
                if (idx >= 0 && idx < MENU_ITEM_COUNT) g->hovered_item = idx;
            }
        }
        if (g->menu_visible && mouse_in_sub) {
            float local_y = mouse.y - (sub_rect.y + MENU_PAD);
            if (local_y >= 0) {
                int idx = (int)(local_y / MENU_ITEM_H);
                if (g->time_submenu_open && idx >= 0 && idx < TIME_ITEM_COUNT)
                    g->hovered_time_item = idx;
                else if (g->inv_submenu_open && idx >= 0 && idx < INV_ITEM_COUNT)
                    g->hovered_inv_item = idx;
            }
        }
    }
}

void ui_draw_3d(const GameState *g, bool hovered)
{
    BeginMode3D(g->camera);

    DrawModelEx(g->assets.farm_model, g->layout.farm_pos,
                (Vector3){ 0.0f, 1.0f, 0.0f }, 0.0f,
                (Vector3){ g->layout.scale, g->layout.scale, g->layout.scale },
                WHITE);

    DrawModelEx(g->assets.farmer_model, g->layout.farmer_pos,
                (Vector3){ 0.0f, 1.0f, 0.0f }, 0.0f,
                (Vector3){ g->layout.scale, g->layout.scale, g->layout.scale },
                hovered ? YELLOW : WHITE);

    DrawPlane(
        (Vector3){ 0.0f, g->layout.water_level, 0.0f },
        (Vector2){ 200.0f, 200.0f },
        (Color){ 0, 119, 190, 200 }
    );

    if (g->assets.has_logo) {
        DrawBillboard(g->camera, g->assets.logo,
                      (Vector3){ 0.0f, 10.0f, -4.0f }, 2.0f, WHITE);
    }

    EndMode3D();
}

void ui_draw_menu(const GameState *g)
{
    const Rectangle r = g->main_rect;

    DrawRectangleRec((Rectangle){ r.x - 4, r.y - 4, r.width + 8, r.height + 8 },
                     COL_PANEL_BORDER);
    DrawRectangleRec(r, COL_PANEL_FILL);

    const char *display_name = (g->hero && g->hero->name[0 + 0] != '\0') ? g->hero->name : "ФЕРМЕР";
    draw_text_ru(g->ui_font, display_name,
                 (Vector2){ r.x + MENU_PAD, r.y + MENU_PAD }, 24.0f, COL_TEXT);

    DrawLine((int)(r.x + MENU_PAD),
             (int)(r.y + MENU_PAD + MENU_HEADER_H - 6),
             (int)(r.x + r.width - MENU_PAD),
             (int)(r.y + MENU_PAD + MENU_HEADER_H - 6),
             (Color){ 60, 35, 18, 255 });

    for (int i = 0; i < MENU_ITEM_COUNT; i++) {
        float y = r.y + MENU_PAD + MENU_HEADER_H + i * MENU_ITEM_H;
        Rectangle row = { r.x + 4, y, r.width - 8, (float)MENU_ITEM_H };
        if (i == g->hovered_item) DrawRectangleRec(row, COL_ITEM_HOVER);
        Color tc = (i == g->hovered_item) ? WHITE : COL_TEXT_DIM;
        draw_text_ru(g->ui_font, menu_items[i],
                     (Vector2){ row.x + 8, row.y + 3 }, 20.0f, tc);
    }

    if (g->time_submenu_open || g->inv_submenu_open) {
        const Rectangle sr = g->sub_rect;
        DrawRectangleRec((Rectangle){ sr.x - 4, sr.y - 4, sr.width + 8, sr.height + 8 },
                         COL_PANEL_BORDER);
        DrawRectangleRec(sr, COL_PANEL_FILL);

        if (g->time_submenu_open) {
            for (int i = 0; i < TIME_ITEM_COUNT; i++) {
                float y = sr.y + MENU_PAD + i * MENU_ITEM_H;
                Rectangle row = { sr.x + 4, y, sr.width - 8, (float)MENU_ITEM_H };
                if (i == g->hovered_time_item) DrawRectangleRec(row, COL_ITEM_HOVER);
                Color tc = (i == g->hovered_time_item) ? WHITE : COL_TEXT_DIM;
                draw_text_ru(g->ui_font, time_items[i],
                             (Vector2){ row.x + 8, row.y + 3 }, 20.0f, tc);
            }
        }
        else if (g->inv_submenu_open) {
            for (int i = 0; i < INV_ITEM_COUNT; i++) {
                float y = sr.y + MENU_PAD + i * MENU_ITEM_H;
                Rectangle row = { sr.x + 4, y, sr.width - 8, (float)MENU_ITEM_H };
                if (i == g->hovered_inv_item) DrawRectangleRec(row, COL_ITEM_HOVER);
                Color tc = (i == g->hovered_inv_item) ? WHITE : COL_TEXT_DIM;
                draw_text_ru(g->ui_font, inv_items[i],
                             (Vector2){ row.x + 8, row.y + 3 }, 20.0f, tc);
            }
        }
    }
}

static void draw_input_modal(const GameState *g, const char *title,
                             const char *hint, const char *input)
{
    int mw = 560, mh = 210;
    int mx = (GetScreenWidth() - mw) / 2;
    int my = (GetScreenHeight() - mh) / 2;

    DrawRectangleRec((Rectangle){ mx - 4, my - 4, mw + 8, mh + 8 }, COL_PANEL_BORDER);
    DrawRectangleRec((Rectangle){ mx, my, mw, mh }, COL_PANEL_FILL);

    draw_text_ru(g->ui_font, title,
                 (Vector2){ mx + 20, my + 20 }, 22.0f, COL_TEXT);
    draw_text_ru(g->ui_font, hint,
                 (Vector2){ mx + 20, my + 48 }, 18.0f, COL_TEXT_DIM);

    Rectangle input_rect = { mx + 20, my + 80, mw - 40, 42 };
    DrawRectangleRec(input_rect, (Color){ 40, 22, 12, 255 });
    DrawRectangleLinesEx(input_rect, 2, (Color){ 180, 150, 120, 255 });

    draw_text_ru(g->ui_font, input,
                 (Vector2){ input_rect.x + 8, input_rect.y + 8 },
                 22.0f, COL_TEXT);

    if (fmod(GetTime(), 1.0) < 0.5) {
float tw = measure_text_ru(g->ui_font, input, 22.0f);
DrawRectangle((int)(input_rect.x + 8 + tw + 2),
(int)(input_rect.y + 8), 2, 26, COL_TEXT);
}
draw_text_ru(g->ui_font, "ENTER — подтвердить, ESC — отмена",
(Vector2){ mx + 20, my + 135 }, 18.0f, COL_TEXT_DIM);
}
void ui_draw_modal(const GameState *g, Vector2 mouse)
{
DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.5f));
if (g->modal == MODAL_CONFIRM_RECREATE) {
int mw = 560, mh = 160;
int mx = (GetScreenWidth() - mw) / 2;
int my = (GetScreenHeight() - mh) / 2;
DrawRectangleRec((Rectangle){ mx - 4, my - 4, mw + 8, mh + 8 }, COL_PANEL_BORDER);
DrawRectangleRec((Rectangle){ mx, my, mw, mh }, COL_PANEL_FILL);
draw_text_ru(g->ui_font, "Персонаж уже существует.",
(Vector2){ mx + 20, my + 20 }, 22.0f, COL_TEXT);
draw_text_ru(g->ui_font, "Удалить его и создать нового?",
(Vector2){ mx + 20, my + 55 }, 22.0f, COL_TEXT);
Rectangle btn_yes = ui_confirm_yes_rect();
Rectangle btn_no  = ui_confirm_no_rect();
bool over_yes = CheckCollisionPointRec(mouse, btn_yes);
bool over_no  = CheckCollisionPointRec(mouse, btn_no);
DrawRectangleRec(btn_yes, over_yes ? COL_ITEM_HOVER : (Color){ 70, 40, 20, 255 });
DrawRectangleRec(btn_no,  over_no  ? COL_ITEM_HOVER : (Color){ 70, 40, 20, 255 });
draw_text_ru(g->ui_font, "Да (Y)", (Vector2){ btn_yes.x + 30, btn_yes.y + 10 }, 20.0f, COL_TEXT);
draw_text_ru(g->ui_font, "Нет (N)", (Vector2){ btn_no.x + 30, btn_no.y + 10 }, 20.0f, COL_TEXT);
}
else if (g->modal == MODAL_NAME_INPUT) {
draw_input_modal(g, "Введите имя фермера:", "", g->name_input);
}
else if (g->modal == MODAL_WAIT_INPUT) {
draw_input_modal(g, "Сколько часов ждать?",
"(нельзя пройти рубеж 02:00 ночи)", g->wait_input);
}
else if (g->modal == MODAL_INV_PLACE_INDEX) {
draw_input_modal(g, "Индекс слота (0-9):", "", g->wait_input);
}
else if (g->modal == MODAL_INV_PLACE_ID) {
draw_input_modal(g, "ID предмета (0-9):", "", g->wait_input);
}
else if (g->modal == MODAL_INV_DISCARD_INDEX) {
draw_input_modal(g, "Индекс слота для удаления (0-9):", "", g->wait_input);
}
else if (g->modal == MODAL_INV_QUICK_ACCESS_ID) {
draw_input_modal(g, "ID предмета для быстрого доступа (0-9):", "", g->wait_input);
}
else if (g->modal == MODAL_SEARCH_INPUT) {
draw_input_modal(g, "Введите название предмета:",
"(например, Дерево)", g->search_input);
}
else if (g->modal == MODAL_SEARCH_RESULT) {
int mw = 660, mh = 200;
int mx = (GetScreenWidth() - mw) / 2;
int my = (GetScreenHeight() - mh) / 2;
DrawRectangleRec((Rectangle){ mx - 4, my - 4, mw + 8, mh + 8 }, COL_PANEL_BORDER);
DrawRectangleRec((Rectangle){ mx, my, mw, mh }, COL_PANEL_FILL);
draw_text_ru(g->ui_font, "Результат поиска",
(Vector2){ mx + 20, my + 18 }, 22.0f, COL_TEXT);
DrawLine(mx + 20, my + 48, mx + mw - 20, my + 48,
(Color){ 60, 35, 18, 255 });
draw_text_ru(g->ui_font, g->search_result_line1,
(Vector2){ mx + 20, my + 62 }, 18.0f, COL_TEXT);
if (g->search_result_line2[0 + 0] != '\0') {
draw_text_ru(g->ui_font, g->search_result_line2,
(Vector2){ mx + 20, my + 92 }, 18.0f, COL_TEXT_DIM);
}
draw_text_ru(g->ui_font, "ESC / ENTER — закрыть",
(Vector2){ mx + 20, my + 150 }, 16.0f, COL_TEXT_DIM);
}
else if (g->modal == MODAL_ENCYCLOPEDIA_INPUT) {
draw_input_modal(g, "Введите поисковое слово:",
"(поиск по input.txt)", g->ency_input);
}
else if (g->modal == MODAL_ENCYCLOPEDIA_RESULT) {
int mw = 620, mh = 200;
int mx = (GetScreenWidth() - mw) / 2;
int my = (GetScreenHeight() - mh) / 2;
DrawRectangleRec((Rectangle){ mx - 4, my - 4, mw + 8, mh + 8 }, COL_PANEL_BORDER);
DrawRectangleRec((Rectangle){ mx, my, mw, mh }, COL_PANEL_FILL);
draw_text_ru(g->ui_font, "Энциклопедия",
(Vector2){ mx + 20, my + 18 }, 22.0f, COL_TEXT);
DrawLine(mx + 20, my + 48, mx + mw - 20, my + 48,
(Color){ 60, 35, 18, 255 });
draw_text_ru(g->ui_font, g->ency_result_message,
(Vector2){ mx + 20, my + 68 }, 18.0f, COL_TEXT);
draw_text_ru(g->ui_font, "ESC / ENTER — закрыть",
(Vector2){ mx + 20, my + 150 }, 16.0f, COL_TEXT_DIM);
}
else if (g->modal == MODAL_STATS && g->hero != NULL) {
int mw = 680;
int line_h = 24;
int pad = 20;
int header_h_m = 44;
int lines = 9;
int mh = header_h_m + lines * line_h + pad * 2 + 40;
int mx = (GetScreenWidth() - mw) / 2;
int my = (GetScreenHeight() - mh) / 2;
DrawRectangleRec((Rectangle){ mx - 4, my - 4, mw + 8, mh + 8 }, COL_PANEL_BORDER);
DrawRectangleRec((Rectangle){ mx, my, mw, mh }, COL_PANEL_FILL);
char title[128];
snprintf(title, sizeof(title), "Статистика игрока %s", g->hero->name);
draw_text_ru(g->ui_font, title,
(Vector2){ mx + pad, (float)(my + pad) }, 22.0f, COL_TEXT);
int y = my + pad + header_h_m;
DrawLine(mx + pad, y, mx + mw - pad, y, (Color){ 60, 35, 18, 255 });
y += 10;
char buf[256];
const Player *h = g->hero;
snprintf(buf, sizeof(buf), "Общее количество сделанных шагов в походах: %d.",
h->player_stats.number_of_steps);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + pad, (float)y }, 18.0f, COL_TEXT_DIM);
y += line_h;
snprintf(buf, sizeof(buf), "Количество добытых ресурсов: %d.",
h->player_stats.quantity_of_extracted_resources);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + pad, (float)y }, 18.0f, COL_TEXT_DIM);
y += line_h;
snprintf(buf, sizeof(buf), "Количество собранных аптечек: %d.",
h->player_stats.number_of_collected_first_aid_kits);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + pad, (float)y }, 18.0f, COL_TEXT_DIM);
y += line_h;
snprintf(buf, sizeof(buf), "Количество побеждённых противников: %d.",
h->player_stats.number_of_defeated_opponents);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + pad, (float)y }, 18.0f, COL_TEXT_DIM);
y += line_h;
snprintf(buf, sizeof(buf), "Максимальный достигнутый этаж: %d.",
h->player_stats.maximum_reached_floor);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + pad, (float)y }, 18.0f, COL_TEXT_DIM);
y += line_h;
snprintf(buf, sizeof(buf), "Максимальный нанесённый урон за один удар: %d.",
h->player_stats.maximum_damage_dealt_in_a_single_hit);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + pad, (float)y }, 18.0f, COL_TEXT_DIM);
y += line_h;
snprintf(buf, sizeof(buf), "Максимальный полученный урон за один удар: %d.",
h->player_stats.maximum_damage_received_in_a_single_hit);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + pad, (float)y }, 18.0f, COL_TEXT_DIM);
y += line_h;
snprintf(buf, sizeof(buf), "Минимальное реальное время этажа: %d сек.",
h->player_stats.minimum_real_time_spent_completing_a_level);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + pad, (float)y }, 18.0f, COL_TEXT_DIM);
y += line_h;
snprintf(buf, sizeof(buf), "Суммарное реальное время в игре: %d сек.",
h->player_stats.total_real_time_spent_playing_as_this_character);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + pad, (float)y }, 18.0f, COL_TEXT_DIM);
y += line_h;
draw_text_ru(g->ui_font, "ESC / ENTER / клик — закрыть",
(Vector2){ mx + pad, (float)(my + mh - 28) },
16.0f, COL_TEXT_DIM);
}
else if (g->modal == MODAL_MESSAGE) {
int mw = 600, mh = 190;
int mx = (GetScreenWidth() - mw) / 2;
int my = (GetScreenHeight() - mh) / 2;
DrawRectangleRec((Rectangle){ mx - 4, my - 4, mw + 8, mh + 8 }, COL_PANEL_BORDER);
DrawRectangleRec((Rectangle){ mx, my, mw, mh }, COL_PANEL_FILL);
draw_text_ru(g->ui_font, g->modal_message,
(Vector2){ mx + 20, my + 25 }, 20.0f, COL_TEXT);
draw_text_ru(g->ui_font, "ESC / ENTER / клик — закрыть",
(Vector2){ mx + 20, my + 120 }, 18.0f, COL_TEXT_DIM);
}
else if (g->modal == MODAL_PLAYER_CARD && g->hero != NULL) {
int mw = 620;
int line_h = 22;
int card_pad = 20;
int header_h_card = 40;
int mh = player_card_height();
int mx = (GetScreenWidth() - mw) / 2;
int my = (GetScreenHeight() - mh) / 2;
if (my < 10) my = 10;
DrawRectangleRec((Rectangle){ mx - 4, my - 4, mw + 8, mh + 8 }, COL_PANEL_BORDER);
DrawRectangleRec((Rectangle){ mx, my, mw, mh }, COL_PANEL_FILL);
char buf[256];
int y = my + card_pad;
draw_text_ru(g->ui_font, "Карточка персонажа",
(Vector2){ mx + card_pad, (float)y }, 24.0f, COL_TEXT);
y += header_h_card;
DrawLine((int)(mx + card_pad), y,
(int)(mx + mw - card_pad), y,
(Color){ 60, 35, 18, 255 });
y += 8;
float fsize = 18.0f;
snprintf(buf, sizeof(buf), "Имя: %s", g->hero->name);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + card_pad, (float)y }, fsize, COL_TEXT);
y += line_h;
snprintf(buf, sizeof(buf), "HP: %d/%d   Выносливость: %d/%d   Золото: %d",
g->hero->hp, g->hero->max_hp,
g->hero->stamina, g->hero->max_stamina,
g->hero->gold);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + card_pad, (float)y }, fsize, COL_TEXT);
y += line_h * 2;
snprintf(buf, sizeof(buf), "Время: День %d, %02d:00",
g->current_day, g->current_hour);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + card_pad, (float)y }, fsize, COL_TEXT);
y += line_h;
if (g->hero->has_relic) {
snprintf(buf, sizeof(buf), "Активная реликвия: %s",
g->hero->active_relic.name);
} else {
snprintf(buf, sizeof(buf), "Активная реликвия: Нет");
}
draw_text_ru(g->ui_font, buf, (Vector2){ mx + card_pad, (float)y }, fsize, COL_TEXT);
y += line_h;
y += 8;
draw_text_ru(g->ui_font, "Инвентарь:",
(Vector2){ mx + card_pad, (float)y }, fsize, COL_TEXT);
y += line_h;
for (int i = 0; i < INVENTORY_SIZE; i++) {
int id = g->hero->inventory[i];
const char *nm = (id >= 0 && id < MAX_ITEMS) ? g->item_names[id] : "?";
snprintf(buf, sizeof(buf), "  Слот %d: [%d] %s", i + 1, id, nm);
draw_text_ru(g->ui_font, buf,
(Vector2){ mx + card_pad, (float)y }, fsize, COL_TEXT_DIM);
y += line_h;
}
y += 8;
draw_text_ru(g->ui_font, "Статистика:",
(Vector2){ mx + card_pad, (float)y }, fsize, COL_TEXT);
y += line_h;
snprintf(buf, sizeof(buf), "  Шагов в походах: %d",
g->hero->player_stats.number_of_steps);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + card_pad, (float)y }, fsize, COL_TEXT_DIM);
y += line_h;
snprintf(buf, sizeof(buf), "  Добыто ресурсов: %d",
g->hero->player_stats.quantity_of_extracted_resources);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + card_pad, (float)y }, fsize, COL_TEXT_DIM);
y += line_h;
snprintf(buf, sizeof(buf), "  Собрано аптечек: %d",
g->hero->player_stats.number_of_collected_first_aid_kits);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + card_pad, (float)y }, fsize, COL_TEXT_DIM);
y += line_h;
snprintf(buf, sizeof(buf), "  Побеждено противников: %d",
g->hero->player_stats.number_of_defeated_opponents);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + card_pad, (float)y }, fsize, COL_TEXT_DIM);
y += line_h;
snprintf(buf, sizeof(buf), "  Максимальный этаж: %d",
g->hero->player_stats.maximum_reached_floor);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + card_pad, (float)y }, fsize, COL_TEXT_DIM);
y += line_h;
snprintf(buf, sizeof(buf), "  Макс. нанесённый урон: %d",
g->hero->player_stats.maximum_damage_dealt_in_a_single_hit);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + card_pad, (float)y }, fsize, COL_TEXT_DIM);
y += line_h;
snprintf(buf, sizeof(buf), "  Макс. полученный урон: %d",
g->hero->player_stats.maximum_damage_received_in_a_single_hit);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + card_pad, (float)y }, fsize, COL_TEXT_DIM);
y += line_h;
snprintf(buf, sizeof(buf), "  Мин. время этажа: %d сек",
g->hero->player_stats.minimum_real_time_spent_completing_a_level);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + card_pad, (float)y }, fsize, COL_TEXT_DIM);
y += line_h;
snprintf(buf, sizeof(buf), "  Суммарное время игры: %d сек",
g->hero->player_stats.total_real_time_spent_playing_as_this_character);
draw_text_ru(g->ui_font, buf, (Vector2){ mx + card_pad, (float)y }, fsize, COL_TEXT_DIM);
y += line_h;
Rectangle btn_close = ui_card_close_rect();
bool over_close = CheckCollisionPointRec(mouse, btn_close);
DrawRectangleRec(btn_close, over_close ? COL_ITEM_HOVER : (Color){ 70, 40, 20, 255 });
draw_text_ru(g->ui_font, "Закрыть",
(Vector2){ btn_close.x + 40, btn_close.y + 8 }, 20.0f, COL_TEXT);
}
else if (g->modal == MODAL_INVENTORY_VIEW && g->hero != NULL) {
int mw = 520;
int line_h = 22;
int pad = 20;
int header_h_m = 40;
int mh = header_h_m + INVENTORY_SIZE * line_h + pad * 2 + 30;
int mx = (GetScreenWidth() - mw) / 2;
int my = (GetScreenHeight() - mh) / 2;
DrawRectangleRec((Rectangle){ mx - 4, my - 4, mw + 8, mh + 8 }, COL_PANEL_BORDER);
DrawRectangleRec((Rectangle){ mx, my, mw, mh }, COL_PANEL_FILL);
draw_text_ru(g->ui_font, "Инвентарь",
(Vector2){ mx + pad, (float)(my + pad) }, 22.0f, COL_TEXT);
int y = my + pad + header_h_m;
DrawLine(mx + pad, y, mx + mw - pad, y, (Color){ 60, 35, 18, 255 });
char buf[128];
for (int i = 0; i < INVENTORY_SIZE; i++) {
int id = g->hero->inventory[i];
const char *nm = (id >= 0 && id < MAX_ITEMS) ? g->item_names[id] : "?";
snprintf(buf, sizeof(buf), "Слот %d: [%d] %s", i + 1, id, nm);
draw_text_ru(g->ui_font, buf,
(Vector2){ mx + pad, (float)(y + i * line_h + 4) },
18.0f, COL_TEXT_DIM);
}
draw_text_ru(g->ui_font, "ESC / ENTER — закрыть",
(Vector2){ mx + pad, (float)(my + mh - 28) },
16.0f, COL_TEXT_DIM);
}
else if (g->modal == MODAL_INV_QUICK_ACCESS_RESULT && g->hero != NULL) {
int mw = 500;
int line_h = 22;
int pad = 20;
int header_h_m = 40;
int status_h = 40;
int mh = header_h_m + status_h + INVENTORY_SIZE * line_h + pad * 2 + 30;
int mx = (GetScreenWidth() - mw) / 2;
int my = (GetScreenHeight() - mh) / 2;
DrawRectangleRec((Rectangle){ mx - 4, my - 4, mw + 8, mh + 8 }, COL_PANEL_BORDER);
DrawRectangleRec((Rectangle){ mx, my, mw, mh }, COL_PANEL_FILL);
draw_text_ru(g->ui_font, "Быстрый доступ",
(Vector2){ mx + pad, (float)(my + pad) }, 22.0f, COL_TEXT);
int y = my + pad + header_h_m;
char status[128];
if (!g->pending_quick_access_found) {
snprintf(status, sizeof(status), "Предмет с ID %d не найден.",
g->pending_quick_access_id);
} else if (g->pending_old_inventory[0 + 0] == g->hero->inventory[0 + 0]) {
snprintf(status, sizeof(status), "Предмет уже в нулевом слоте.");
} else {
snprintf(status, sizeof(status), "Предмет перемещён в нулевой слот.");
}
draw_text_ru(g->ui_font, status, (Vector2){ mx + pad, (float)y }, 18.0f, COL_TEXT);
y += status_h;
draw_text_ru(g->ui_font, "ДО", (Vector2){ mx + pad, (float)y }, 18.0f, COL_TEXT);
draw_text_ru(g->ui_font, "ПОСЛЕ", (Vector2){ mx + pad + 180, (float)y }, 18.0f, COL_TEXT);
y += line_h;
char buf[64];
for (int i = 0; i < INVENTORY_SIZE; i++) {
snprintf(buf, sizeof(buf), "%d", g->pending_old_inventory[i]);
draw_text_ru(g->ui_font, buf,
(Vector2){ mx + pad + 4, (float)(y + i * line_h) },
18.0f, COL_TEXT_DIM);
snprintf(buf, sizeof(buf), "%d", g->hero->inventory[i]);
draw_text_ru(g->ui_font, buf,
(Vector2){ mx + pad + 184, (float)(y + i * line_h) },
18.0f, COL_TEXT_DIM);
}
draw_text_ru(g->ui_font, "ESC / ENTER — закрыть",
(Vector2){ mx + pad, (float)(my + mh - 28) },
16.0f, COL_TEXT_DIM);
}
}
void ui_draw_footer(const GameState *g)
{
draw_text_ru(g->ui_font, g->last_stub_message,
(Vector2){ 10, (float)GetScreenHeight() - 32 },
18.0f, DARKBROWN);
if (!g->game_started && g->modal == MODAL_NONE) {
float prompt_fade = 1.0f;
if (g->cam_anim.active) prompt_fade = 1.0f - g->cam_anim.t;
if (prompt_fade > 0.0f) {
float alpha = 0.2f + 0.8f * ((sinf((float)GetTime() * 2.0f) + 1.0f) * 0.5f);
alpha *= prompt_fade;
float tw = MeasureText(PROMPT_TEXT, 30);
int posx = (int)((GetScreenWidth() - tw) / 2);
int posy = GetScreenHeight() - 80;
DrawText(PROMPT_TEXT, posx, posy, 30, Fade(DARKGRAY, alpha));
}
}
}
void ui_draw_adventure(const GameState *g){
const AdventureState *adv = &g->adv;
Player *hero = g->hero;
Map *m = adv->map;
if (!m || !hero) return;
BeginMode3D(adv->camera);
DrawPlane(
(Vector3){ m->width * 0.5f, -0.07f, m->height * 0.5f },
(Vector2){ 100.0f, 100.0f },
(Color){ 20, 20, 30, 255 }
);
for (int y = 0; y < m->height; y++) {
for (int x = 0; x < m->width; x++) {
int dx = x - hero->x, dy = y - hero->y;
if (dx * dx + dy * dy > FOG_RADIUS * FOG_RADIUS) continue;
char t = m->tiles[y][x];
float cx = x + 0.5f, cz = y + 0.5f;
if (t == '#') {
DrawCube((Vector3){ cx, 0.5f, cz }, 1.0f, 1.0f, 1.0f, DARKGRAY);
continue;
}
Color floor_c = ((x + y) & 1) ? (Color){ 60, 100, 60, 255 }
: (Color){ 70, 110, 70, 255 };
if (t == '~') floor_c = (Color){ 150, 200, 230, 255 };
DrawCube((Vector3){ cx, -0.05f, cz }, 1.0f, 0.1f, 1.0f, floor_c);
if (t == 'D') DrawCube((Vector3){ cx, 0.15f, cz }, 0.4f, 0.3f, 0.4f, PURPLE);
if (t == 'U' || t == 'E') DrawCube((Vector3){ cx, 0.15f, cz }, 0.4f, 0.3f, 0.4f, GOLD);
if (t == 'X') DrawSphere((Vector3){ cx, 0.3f, cz }, 0.25f, GOLD);
if (t == ',') DrawCube((Vector3){ cx, 0.07f, cz }, 0.2f, 0.15f, 0.2f, BROWN);
if (t == '+') DrawSphere((Vector3){ cx, 0.3f, cz }, 0.22f, LIME);
if (t == 'T' && g->assets.has_tree) {
ModelFit f = g->assets.tree_fit;
DrawModelEx(g->assets.tree_model,
(Vector3){ cx + f.offset.x, f.offset.y, cz + f.offset.z },
(Vector3){ 0, 1, 0 }, (float)((x * 73 + y * 37) % 360),
(Vector3){ f.scale, f.scale, f.scale }, WHITE);
}
    if (t == 'R' && g->assets.has_rock) {
        ModelFit f = g->assets.rock_fit;
        DrawModelEx(g->assets.rock_model,
        (Vector3){ cx + f.offset.x, f.offset.y, cz + f.offset.z },
        (Vector3){ 0, 1, 0 }, (float)((x * 31 + y * 17) % 360),
        (Vector3){ f.scale, f.scale, f.scale }, WHITE);
    }
    if (t == 'M' && g->assets.has_boss) {
        ModelFit f = g->assets.boss_fit;
        DrawModelEx(g->assets.boss_model,
        (Vector3){ cx + f.offset.x, f.offset.y, cz + f.offset.z },
        (Vector3){ 0, 1, 0 }, 0.0f,
        (Vector3){ f.scale * 0.8f, f.scale * 0.8f, f.scale * 0.8f },
        LIGHTGRAY);
    }
    if (t == 'B' && g->assets.has_boss) {
        ModelFit f = g->assets.boss_fit;
        DrawModelEx(g->assets.boss_model,
        (Vector3){ cx + f.offset.x, f.offset.y, cz + f.offset.z },
        (Vector3){ 0, 1, 0 }, 0.0f,
        (Vector3){ f.scale * 1.5f, f.scale * 1.5f, f.scale * 1.5f },
        RED);
    }
}
}
    
    DrawCubeWires((Vector3){ hero->x + 0.5f, 0.05f, hero->y + 0.5f }, 1.0f, 0.1f, 1.0f, RED);

    if (g->assets.farmer_fit.scale > 0.0f) {
        ModelFit f = g->assets.farmer_fit;
        float rad = adv->hero_yaw * DEG2RAD;
        float rx = f.offset.x * cosf(rad) + f.offset.z * sinf(rad);
        float rz = -f.offset.x * sinf(rad) + f.offset.z * cosf(rad);

        Vector3 hp = { hero->x + 0.5f + rx, f.offset.y, hero->y + 0.5f + rz };
        DrawModelEx(g->assets.farmer_model, hp,
                    (Vector3){ 0, 1, 0 }, adv->hero_yaw,
                    (Vector3){ f.scale, f.scale, f.scale }, WHITE);
    } else {
        DrawCube((Vector3){ hero->x + 0.5f, 0.5f, hero->y + 0.5f }, 0.6f, 1.0f, 0.6f, BEIGE);
    }

EndMode3D();
char buf[256];
snprintf(buf, sizeof(buf),
"HP: %d/%d | Выносливость: %d/%d | Золото: %d | Этаж: %d | Время: %02d:00",
hero->hp, hero->max_hp, hero->stamina, hero->max_stamina,
hero->gold, m->depth, g->current_hour);
draw_text_ru(g->ui_font, buf, (Vector2){ 10, 10 }, 20.0f, WHITE);
if (hero->has_relic) {
snprintf(buf, sizeof(buf), "Реликвия: %s", hero->active_relic.name);
draw_text_ru(g->ui_font, buf, (Vector2){ 10, 34 }, 18.0f, WHITE);
}
snprintf(buf, sizeof(buf), "Последнее действие: %s", adv->last_action);
draw_text_ru(g->ui_font, buf, (Vector2){ 10, 58 }, 18.0f, WHITE);
snprintf(buf, sizeof(buf), "Нанесённый урон: %d | Потеряно HP: %d",
adv->last_damage, adv->losted_hp);
draw_text_ru(g->ui_font, buf, (Vector2){ 10, 78 }, 18.0f, WHITE);
snprintf(buf, sizeof(buf), "Последний предмет: %s", adv->last_received_item);
draw_text_ru(g->ui_font, buf, (Vector2){ 10, 98 }, 18.0f, WHITE);
draw_text_ru(g->ui_font, "W/A/S/D или стрелки - идти на 1 клетку, Q - выход",
(Vector2){ 10, (float)GetScreenHeight() - 30 }, 16.0f, LIGHTGRAY);
if (adv->modal != ADV_MODAL_NONE) {
DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.5f));
int mw = 600, mh = 180;
int mx = (GetScreenWidth() - mw) / 2;
int my = (GetScreenHeight() - mh) / 2;
DrawRectangleRec((Rectangle){ mx - 4, my - 4, mw + 8, mh + 8 },
(Color){ 40, 22, 12, 245 });
DrawRectangleRec((Rectangle){ mx, my, mw, mh },
(Color){ 90, 50, 25, 245 });
draw_text_ru(g->ui_font, adv->modal_message,
(Vector2){ mx + 20, my + 30 }, 20.0f,
(Color){ 235, 220, 200, 255 });
const char *hint = "";
if (adv->modal == ADV_MODAL_CONFIRM_INTERACT) hint = "Y — да, N — нет";
else if (adv->modal == ADV_MODAL_MESSAGE) hint = "ENTER / ESC / клик — закрыть";
else if (adv->modal == ADV_MODAL_RELIC) hint = "1 — надеть, 2 — продать";
draw_text_ru(g->ui_font, hint,
(Vector2){ mx + 20, my + mh - 40 }, 18.0f,
(Color){ 190, 170, 150, 255 });
}
}