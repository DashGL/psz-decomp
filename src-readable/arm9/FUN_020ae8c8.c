// FUN_020ae8c8 - readable. matched: src/arm9/FUN_020ae8c8.c
/* Switch the camera controller's transition mode (0..10), copying pose from the active scene camera. */
#define G8_USE_ARM_CRT_CLEAR
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void CameraCtrl_SetTransitionMode(G8CameraObj *cam, int mode)
{
    if (mode >= 0 && mode < G8_CAM_MODE_LIMIT) {
        cam->transition_mode = mode;
        s32 dist = 0;
        cam->transition_timer = 0;
        u16 yaw = 0;
        u16 pitch = 0;
        VecFx32 target_pos;
        crt_clear(G8_AS_U8_PTR(&target_pos), sizeof(target_pos));
        G8RenderSceneMgr *scene = g_G8RenderSceneMgr;
        if (scene) {
            G8CameraObj *active_cam = scene->cameras[scene->active_camera_idx];
            if (active_cam) {
                yaw = active_cam->cam_yaw;
                pitch = active_cam->cam_pitch;
                dist = active_cam->cam_dist;
                target_pos = active_cam->get_target_pos();
            }
        }
        cam->saved_dist = dist;
        cam->saved_yaw = yaw;
        cam->cam_dist = dist;
        cam->cam_yaw = yaw;
        cam->set_pitch(pitch);
        cam->set_target_pos(target_pos.x, target_pos.y, target_pos.z);
        cam->commit_transition();
    }
}

#ifdef __cplusplus
}
#endif
