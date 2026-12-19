#include "game_animation.h"

void start_game_animation(Camera3D *camera, CameraAnimation *anim,
                          Vector3 farmer_center, float surface_y){
    anim->active   = true;
    anim->t        = 0.0f;
    anim->duration = 2.0f;

    anim->start_pos    = camera->position;
    anim->start_target = camera->target;

    Vector3 end_target = {
        farmer_center.x,
        farmer_center.y + 0.4f,
        farmer_center.z
    };

    const float end_dist  = 5.0f;
    const float end_pitch = 10.0f * DEG2RAD;

    Vector3 end_pos = {
        end_target.x,
        end_target.y + sinf(end_pitch) * end_dist,
        end_target.z + cosf(end_pitch) * end_dist
    };

    float min_y = surface_y + 0.5f;
    if (end_pos.y < min_y) end_pos.y = min_y;

    anim->end_pos    = end_pos;
    anim->end_target = end_target;
}

bool update_game_animation(Camera3D *camera, CameraAnimation *anim, float dt){
    if (!anim->active) return true;

    anim->t += dt / anim->duration;
    if (anim->t >= 1.0f) anim->t = 1.0f;

    float p = anim->t;
    float eased = p * p * (3.0f - 2.0f * p);

    camera->position = Vector3Lerp(anim->start_pos,    anim->end_pos,    eased);
    camera->target   = Vector3Lerp(anim->start_target, anim->end_target, eased);

    if (anim->t >= 1.0f) {
        anim->active = false;
        return true;
    }
    return false;
}