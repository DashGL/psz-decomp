// FUN_020ae7d4 - readable. matched: src/arm9/FUN_020ae7d4.c
/* Advance the camera transition timer, interpolate distance and yaw toward the active preset, and commit pose. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void CameraCtrl_TickTransition(G8CameraObj *cam)
{
    G8CamPresetEntry *preset = &g_G8CamPresetTable[cam->transition_mode];
    s32 total_dur = preset->duration;
    if (total_dur > 0 && cam->transition_timer / 30 < total_dur) {
        cam->transition_timer += FX32_ONE;
        int alpha = ((cam->transition_timer / 30) << FX32_SHIFT) / preset->duration;
        if (alpha >= FX32_ONE)
            alpha = FX32_ONE;
        int interp_dist = (preset->target_dist * alpha + cam->saved_dist * (FX32_ONE - alpha)) >> FX32_SHIFT;
        u16 interp_yaw = G8Camera_LerpAngle(cam, cam->saved_yaw, preset->target_yaw, alpha);
        cam->cam_dist = interp_dist;
        cam->cam_yaw = interp_yaw;
    } else {
        cam->cam_dist = preset->target_dist;
        cam->cam_yaw = preset->target_yaw;
    }
    int commit_mode = preset->commit_mode;
    if (commit_mode == 2) {
        cam->set_pitch(cam->target_pitch);
        cam->commit_transition();
        return;
    } else if (commit_mode == 1) {
        cam->set_target_pos(cam->target_x, cam->target_y, cam->target_z);
        cam->set_pitch(cam->target_pitch);
        cam->commit_transition();
        return;
    }
    G8Camera_TickDefault(cam);
}

#ifdef __cplusplus
}
#endif
