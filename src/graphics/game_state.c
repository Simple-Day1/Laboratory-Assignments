#include "game_state.h"
#include "domain/utils.h"
#include <stdio.h>
#include <string.h>

int game_state_init(GameState *g)
{
    memset(g, 0, sizeof(*g));
    g->current_day = INITIAL_DAY;
    g->current_hour = INITIAL_HOUR;
    g->hovered_item = -1;
    g->hovered_time_item = -1;
    g->hovered_inv_item = -1;
    g->pending_inv_index = -1;
    strcpy(g->last_stub_message, "Действий пока не было");

    load_items("items.txt", g->item_names);

    g->ui_font = load_cyrillic_font("resources/fonts/arial.ttf", 22);

    if (world_load(&g->assets,
                   "resources/models/farmer.glb",
                   "resources/models/farm.glb",
                   "resources/textures/happy_farm_logo.png") != 0) {
        UnloadFont(g->ui_font);
        return 1;
    }

    world_layout_init(&g->layout, &g->assets);
    world_init_camera(&g->camera, &g->layout);

    return 0;
}

void game_state_cleanup(GameState *g)
{
    if (g->hero) free_player(g->hero);
    world_unload(&g->assets);
    UnloadFont(g->ui_font);
}

void game_stub_action(GameState *g, const char *name)
{
    snprintf(g->last_stub_message, sizeof(g->last_stub_message),
             "Заглушка: %s", name);
    printf("[STUB] %s\n", name);
}