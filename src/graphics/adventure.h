#ifndef ADVENTURE_H
#define ADVENTURE_H

#include <stdbool.h>
#include <stdint.h>
#include <time.h>
#include "raylib.h"
#include "domain/map.h"
#include "domain/player.h"
#include "domain/constants.h"

typedef enum {
    ADV_MODAL_NONE = 0,
    ADV_MODAL_CONFIRM_INTERACT,
    ADV_MODAL_MESSAGE,
    ADV_MODAL_RELIC
} AdvModalState;

typedef struct {
    bool active;
    Map *map;
    Camera3D camera;

    float hero_yaw;

    AdvModalState modal;
    char modal_message[512];

    int pending_entity_idx;
    int pending_x;
    int pending_y;
    char pending_tile;

    bool finish_after_message;
    bool emergency;
    bool after_message_relic;
    Relic pending_relic;

    char last_action[128];
    char last_received_item[128];
    int last_damage;
    int losted_hp;
    int last_item_id;

    int count_of_items;
    int count_of_defeated_monsters;

    time_t session_start;
    time_t floor_start;

    bool has_corpse;
    int conserve_gold;
    int conserve_last_item_id;
    int conserve_depth;
    uint8_t conserve_x;
    uint8_t conserve_y;
} AdventureState;

#endif