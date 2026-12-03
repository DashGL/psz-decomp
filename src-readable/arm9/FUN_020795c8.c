// FUN_020795c8 - readable. matched: src/arm9/FUN_020795c8.c
/* Handle camera yaw rotation inputs and smooth preset toggle blending (0 <-> 1) over 16 frames, then commit pose. */
#include "psz_game_v8.h"

#pragma opt_propagation off

#ifdef __cplusplus
extern "C" {
#endif

void CameraToggle_TickInput(G8ToggleZoomCam *cam)
{
    if (cam->input_enabled) {
        if (G8Input_IsHeld(0x200))
            cam->yaw -= 0x200;
        else if (G8Input_IsHeld(0x100))
            cam->yaw += 0x200;
    }
    switch (cam->blend_state) {
    case 0:
        if (cam->input_enabled && G8QuestCond_Check(0x400)) {
            if (!cam->active_preset) {
                cam->blend_state = 1;
                G8CamToggle_SetPreset(cam, 2, 0);
                G8CamToggle_CopyPose(cam->cur_pose, cam->poses[0]);
                g_G8CamToggleTimer = 0;
            } else if (cam->active_preset == 1) {
                cam->blend_state = 2;
                G8CamToggle_SetPreset(cam, 2, 0);
                G8CamToggle_CopyPose(cam->cur_pose, cam->poses[1]);
                g_G8CamToggleTimer = 0;
            }
        }
        break;
    case 1:
    case 2: {
        int from_idx;
        switch (cam->blend_state) {
        case 1: from_idx = 0; break;
        default: from_idx = 1; break;
        }
        int to_idx = cam->blend_state == 1;
        g_G8CamToggleTimer += 2;
        G8CamToggle_LerpPose(cam, cam->cur_pose, cam->poses[from_idx], cam->poses[to_idx], g_G8CamToggleTimer);
        if (g_G8CamToggleTimer >= 0x10) {
            cam->blend_state = 0;
            G8CamToggle_SetPreset(cam, to_idx, 0);
        }
        break;
    }
    }
    cam->commit_pose();
}

#ifdef __cplusplus
}
#endif
