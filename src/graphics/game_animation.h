#ifndef GAME_ANIMATION_H
#define GAME_ANIMATION_H

#include "raylib.h"
#include "raymath.h"

typedef struct {
    bool    active;
    float   t;
    float   duration;
    Vector3 start_pos;
    Vector3 start_target;
    Vector3 end_pos;
    Vector3 end_target;
} CameraAnimation;

void start_game_animation(Camera3D *camera, CameraAnimation *anim, Vector3 farmer_center, float surface_y);
bool update_game_animation(Camera3D *camera, CameraAnimation *anim, float dt);

#endif