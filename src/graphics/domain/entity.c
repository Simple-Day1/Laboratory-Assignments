#include "entity.h"
#include <stdlib.h>
#include <stdio.h>

Entity* create_entity(int x, int y, EntityType entity_type, uint8_t drop_item_id,
                      int hp, int max_hp, int attack, int defence, bool is_alive)
{
    Entity *entity = (Entity*)malloc(sizeof(Entity));
    if (!entity) {
        printf("Ошибка выделения памяти!\n");
        return NULL;
    }

    entity->x = x;
    entity->y = y;
    entity->entity_type = entity_type;
    entity->drop_item_id = drop_item_id;
    entity->hp = hp;
    entity->max_hp = max_hp;
    entity->attack = attack;
    entity->defence = defence;
    entity->is_alive = is_alive;

    return entity;
}

void destroy_entity(Entity *entity){
    if (entity) free(entity);
}