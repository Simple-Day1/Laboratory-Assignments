#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "raylib.h"
#include "domain/constants.h"
#include "domain/player.h"
#include "game_animation.h"
#include "ui_common.h"
#include "world.h"
#include "adventure.h"

#define MENU_ITEM_COUNT 11
#define TIME_ITEM_COUNT 3
#define INV_ITEM_COUNT  4

typedef enum {
    MODAL_NONE = 0,
    MODAL_NAME_INPUT,
    MODAL_CONFIRM_RECREATE,
    MODAL_PLAYER_CARD,
    MODAL_MESSAGE,
    MODAL_WAIT_INPUT,
    MODAL_INVENTORY_VIEW,
    MODAL_INV_PLACE_INDEX,
    MODAL_INV_PLACE_ID,
    MODAL_INV_DISCARD_INDEX,
    MODAL_INV_QUICK_ACCESS_ID,
    MODAL_INV_QUICK_ACCESS_RESULT,
    MODAL_SEARCH_INPUT,
    MODAL_SEARCH_RESULT,
    MODAL_ENCYCLOPEDIA_INPUT,
    MODAL_ENCYCLOPEDIA_RESULT,
    MODAL_STATS
} ModalState;

typedef struct {
    Player *hero;
    int current_day;
    int current_hour;
    char item_names[MAX_ITEMS][MAX_NAME_LEN];

    WorldAssets assets;
    WorldLayout layout;
    Camera3D camera;
    CameraAnimation cam_anim;

    AdventureState adv;

    bool game_started;
    Font ui_font;
    char last_stub_message[128];

    bool menu_visible;
    bool time_submenu_open;
    bool inv_submenu_open;
    int  hovered_item;
    int  hovered_time_item;
    int  hovered_inv_item;
    Vector2 menu_anchor;
    Rectangle main_rect;
    Rectangle sub_rect;

    ModalState modal;
    char name_input[MAX_NAME_LEN];
    char wait_input[16];
    char modal_message[256];

    int pending_inv_index;
    uint8_t pending_old_inventory[INVENTORY_SIZE];
    uint8_t pending_quick_access_id;
    bool pending_quick_access_found;

    char search_input[MAX_NAME_LEN];
    char search_result_line1[256];
    char search_result_line2[256];

    char ency_input[128];
    char ency_result_message[256];
} GameState;

int  game_state_init(GameState *g);
void game_state_cleanup(GameState *g);
void game_stub_action(GameState *g, const char *name);

#endif