#include "world.h"
#include <stdio.h>
#include <math.h>

static ModelFit compute_fit(Model m, float target_height)
{
    ModelFit f = {0};
    BoundingBox bb = GetModelBoundingBox(m);
    float h = bb.max.y - bb.min.y;
    if (h <= 0.0001f) h = 1.0f;
    f.scale = target_height / h;
    f.offset.x = -(bb.min.x + bb.max.x) * 0.5f * f.scale;
    f.offset.y = -bb.min.y * f.scale;
    f.offset.z = -(bb.min.z + bb.max.z) * 0.5f * f.scale;
    return f;
}

int world_load(WorldAssets *a,
               const char *farmer_path,
               const char *farm_path,
               const char *logo_path)
{
    a->has_logo = false;
    a->has_tree = false;
    a->has_rock = false;
    a->has_boss = false;

    a->logo = LoadTexture(logo_path);
    if (a->logo.id != 0) a->has_logo = true;
    else printf("Dont find %s\n", logo_path);

    a->farmer_model = LoadModel(farmer_path);
    if (a->farmer_model.meshCount == 0) {
        printf("Dont find %s\n", farmer_path);
        if (a->has_logo) UnloadTexture(a->logo);
        return 1;
    }

    a->farm_model = LoadModel(farm_path);
    if (a->farm_model.meshCount == 0) {
        printf("Dont find %s\n", farm_path);
        UnloadModel(a->farmer_model);
        if (a->has_logo) UnloadTexture(a->logo);
        return 1;
    }

    if (FileExists("resources/models/tree.glb")) {
        a->tree_model = LoadModel("resources/models/tree.glb");
        if (a->tree_model.meshCount > 0) {
            a->has_tree = true;
            a->tree_fit = compute_fit(a->tree_model, 1.5f);
        }
    }
    if (FileExists("resources/models/rock.glb")) {
        a->rock_model = LoadModel("resources/models/rock.glb");
        if (a->rock_model.meshCount > 0) {
            a->has_rock = true;
            a->rock_fit = compute_fit(a->rock_model, 0.8f);
        }
    }
    if (FileExists("resources/models/boss.glb")) {
        a->boss_model = LoadModel("resources/models/boss.glb");
        if (a->boss_model.meshCount > 0) {
            a->has_boss = true;
            a->boss_fit = compute_fit(a->boss_model, 1.2f);
        }
    }

    a->farmer_fit = compute_fit(a->farmer_model, 1.0f);
    return 0;
}

void world_unload(WorldAssets *a)
{
    if (a->has_logo) UnloadTexture(a->logo);
    UnloadModel(a->farmer_model);
    UnloadModel(a->farm_model);
    if (a->has_tree) UnloadModel(a->tree_model);
    if (a->has_rock) UnloadModel(a->rock_model);
    if (a->has_boss) UnloadModel(a->boss_model);
}

void world_layout_init(WorldLayout *l, const WorldAssets *a)
{
    l->farm_bb   = GetModelBoundingBox(a->farm_model);
    l->farmer_bb = GetModelBoundingBox(a->farmer_model);

    Vector3 farm_size = {
        l->farm_bb.max.x - l->farm_bb.min.x,
        l->farm_bb.max.y - l->farm_bb.min.y,
        l->farm_bb.max.z - l->farm_bb.min.z
    };
    float farm_max_dim = fmaxf(farm_size.x, fmaxf(farm_size.y, farm_size.z));
    l->scale = 10.0f / farm_max_dim;

    l->world_offset = (Vector3){
        -(l->farm_bb.min.x + l->farm_bb.max.x) * 0.5f * l->scale,
        -l->farm_bb.min.y * l->scale,
        -(l->farm_bb.min.z + l->farm_bb.max.z) * 0.5f * l->scale
    };

    l->farm_pos   = l->world_offset;
    l->farmer_pos = l->world_offset;

    l->farmer_center = (Vector3){
        (l->farmer_bb.min.x + l->farmer_bb.max.x) * 0.5f * l->scale + l->world_offset.x,
        (l->farmer_bb.min.y + l->farmer_bb.max.y) * 0.5f * l->scale + l->world_offset.y,
        (l->farmer_bb.min.z + l->farmer_bb.max.z) * 0.5f * l->scale + l->world_offset.z
    };

    l->surface_y   = l->farmer_bb.min.y * l->scale + l->world_offset.y;
    l->water_level = l->surface_y - 0.4f;
}

void world_init_camera(Camera3D *cam, const WorldLayout *l)
{
    cam->target = (Vector3){
        l->farmer_center.x,
        l->farmer_center.y + 0.5f,
        l->farmer_center.z - 1.0f
    };

    const float cam_dist  = 12.0f;
    const float cam_pitch = 18.0f * DEG2RAD;

    cam->position = (Vector3){
        cam->target.x,
        cam->target.y + sinf(cam_pitch) * cam_dist,
        cam->target.z + cosf(cam_pitch) * cam_dist
    };
    cam->up         = (Vector3){ 0.0f, 1.0f, 0.0f };
    cam->fovy       = 45.0f;
    cam->projection = CAMERA_PERSPECTIVE;
}

BoundingBox world_farmer_bb(const WorldLayout *l)
{
    BoundingBox wb = {
        { l->farmer_pos.x + l->farmer_bb.min.x * l->scale,
          l->farmer_pos.y + l->farmer_bb.min.y * l->scale,
          l->farmer_pos.z + l->farmer_bb.min.z * l->scale },
        { l->farmer_pos.x + l->farmer_bb.max.x * l->scale,
          l->farmer_pos.y + l->farmer_bb.max.y * l->scale,
          l->farmer_pos.z + l->farmer_bb.max.z * l->scale }
    };
    return wb;
}

bool world_is_mouse_over_farmer(Camera3D camera, const WorldLayout *layout)
{
    Vector2 mouse = GetMousePosition();
    Ray ray = GetMouseRay(mouse, camera);
    BoundingBox bb = world_farmer_bb(layout);
    return GetRayCollisionBox(ray, bb).hit;
}