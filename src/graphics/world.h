#ifndef WORLD_H
#define WORLD_H

#include "raylib.h"
#include "raymath.h"

typedef struct {
    float scale;
    Vector3 offset;
} ModelFit;

typedef struct {
    Model farmer_model;
    Model farm_model;
    Model tree_model;
    Model rock_model;
    Model boss_model;
    Texture2D logo;
    bool has_logo;
    bool has_tree;
    bool has_rock;
    bool has_boss;
    ModelFit farmer_fit;
    ModelFit tree_fit;
    ModelFit rock_fit;
    ModelFit boss_fit;
} WorldAssets;

typedef struct {
    float scale;
    Vector3 world_offset;
    Vector3 farm_pos;
    Vector3 farmer_pos;
    Vector3 farmer_center;
    float surface_y;
    float water_level;
    BoundingBox farm_bb;
    BoundingBox farmer_bb;
} WorldLayout;

int world_load(WorldAssets *assets,
               const char *farmer_path,
               const char *farm_path,
               const char *logo_path);
void world_unload(WorldAssets *assets);

void world_layout_init(WorldLayout *layout, const WorldAssets *assets);
void world_init_camera(Camera3D *camera, const WorldLayout *layout);

BoundingBox world_farmer_bb(const WorldLayout *layout);
bool world_is_mouse_over_farmer(Camera3D camera, const WorldLayout *layout);

#endif