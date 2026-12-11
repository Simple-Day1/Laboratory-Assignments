#ifndef ENTITY_H
#define ENTITY_H

#include "constants.h"
#include <stdint.h>


typedef enum {
    ENT_TREE, 
    ENT_ROCK, 
    ENT_HEAL, 
    ENT_MONSTER
} EntityType;

typedef struct {
    int x, y;
    EntityType entity_type;
    uint8_t drop_item_id;
    int hp;
    int max_hp;
    int attack;
    int defence;
    bool is_alive;
} Entity;

Entity* create_entity(int x, int y, EntityType entity_type, uint8_t drop_item_id, int hp, int max_hp, int attack, int defence, bool is_alive);
void destroy_entity(Entity *entity);

#endif