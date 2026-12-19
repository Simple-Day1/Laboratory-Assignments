#ifndef GAME_UI_H
#define GAME_UI_H

#include "game_state.h"

void ui_compute_layout(GameState *g, Vector2 mouse, bool hovered);

void ui_draw_3d(const GameState *g, bool hovered);
void ui_draw_menu(const GameState *g);
void ui_draw_modal(const GameState *g, Vector2 mouse);
void ui_draw_footer(const GameState *g);
void ui_draw_adventure(const GameState *g);

Rectangle ui_confirm_yes_rect(void);
Rectangle ui_confirm_no_rect(void);
Rectangle ui_card_close_rect(void);

#endif