// FUN_020b1504 - readable. matched: src/arm9/FUN_020b1504.c
/* Tick a skill effect actor by its kind (1..4) and linearly interpolate camera distance for the local owner. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void SkillFxActor_TickAndZoom(G8SkillFxActor *fx)
{
    switch (fx->skill_kind) {
    case G8_SKILL_FX_KIND_1:
        G8SkillFx_TickKind1(fx);
        break;
    case G8_SKILL_FX_KIND_2:
        G8SkillFx_TickKind2(fx);
        break;
    case G8_SKILL_FX_KIND_3:
        G8SkillFx_TickKind3(fx);
        break;
    case G8_SKILL_FX_KIND_4:
        G8SkillFx_TickKind4(fx);
        break;
    }
    if (fx->owner_id == G8LocalPlayer_GetId()) {
        u16 blend_len = fx->blend_duration;
        if (blend_len) {
            u16 total = fx->total_frames;
            u16 elapsed = fx->elapsed_frames;
            if (elapsed > total - G8_SKILL_CAM_LEAD_FRAMES) {
                G8RenderSceneMgr *scene = g_G8RenderSceneMgr;
                if (scene) {
                    G8CameraObj *cam = scene->cameras[scene->active_camera_idx];
                    if (cam) {
                        s16 kind = fx->skill_kind;
                        s32 target_dist;
                        s32 step_val;
                        s32 cam_dist;
                        if (kind == G8_SKILL_FX_KIND_3)
                            target_dist = G8_SKILL_CAM_DIST_KIND3;
                        else if (kind == G8_SKILL_FX_KIND_1)
                            target_dist = G8_SKILL_CAM_DIST_KIND1;
                        else
                            target_dist = G8_SKILL_CAM_DIST_DEFAULT;
                        step_val = G8Math_DivS32(target_dist - G8_SKILL_CAM_BASE_DIST, blend_len);
                        cam_dist = (total - elapsed) * step_val + G8_SKILL_CAM_BASE_DIST;
                        if (cam_dist < G8_SKILL_CAM_BASE_DIST)
                            cam_dist = G8_SKILL_CAM_BASE_DIST;
                        cam->set_distance(cam_dist);
                    }
                }
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
