// FUN_02084090 - readable. matched: src/arm9/FUN_02084090.c
/* Smoothly interpolate boss camera distance and pitch between close and far zoom modes based on target flag bit 4. */
#include "psz_game_v8.h"

#pragma always_inline on

#ifdef __cplusplus
extern "C" {
#endif

void BossCam_TickZoomLerp(G8BossIntroCam *cam)
{
    G8BossCamZoomState *zoom = &cam->zoom;
    G8BossCamTargetActor *boss_actor = G8BossCam_GetTarget(cam);
    int target_dist, target_pitch, blend_weight;
    if (boss_actor) {
        if (!zoom->zoom_mode && G8_ActorHasCamFlag(boss_actor)) {
            zoom->zoom_mode = 1;
            zoom->zoom_progress = g_G8MaxDistance_Unk;
            zoom->zoom_start_dist = cam->cam_dist;
            zoom->zoom_start_pitch = cam->cam_pitch;
        } else if (zoom->zoom_mode == 1 && !G8_ActorHasCamFlag(boss_actor)) {
            zoom->zoom_mode = 0;
            zoom->zoom_progress = g_G8MaxDistance_Unk;
            zoom->zoom_start_dist = cam->cam_dist;
            zoom->zoom_start_pitch = cam->cam_pitch;
        }
    }
    target_dist = 0;
    target_pitch = 0;
    switch (zoom->zoom_mode) {
    case 0:
        target_dist = 21504;
        target_pitch = 2048;
        break;
    case 1:
        target_dist = 25267;
        target_pitch = 96;
        break;
    }
    if (G8_CamLerpActive(zoom)) {
        if (!(g_G8BossCamLerpInit[4] & 1)) {
            g_G8BossCamLerpStep[1] = 137;
            g_G8BossCamLerpInit[4] |= 1;
        }
        blend_weight = FX32_ONE - zoom->zoom_progress;
        target_dist += G8_Fx32Mul(zoom->zoom_start_dist - target_dist, blend_weight);
        target_pitch = G8_AS_U16(target_pitch + G8_Fx32Mul(zoom->zoom_start_pitch - target_pitch, blend_weight));
        zoom->zoom_progress += g_G8BossCamLerpStep[1];
    }
    cam->cam_dist = target_dist;
    cam->cam_pitch = target_pitch;
    G8Camera_TickDefault(cam);
}

#ifdef __cplusplus
}
#endif
