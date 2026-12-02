// FUN_0203d448 - readable. matched: src/arm9/FUN_0203d448.c
/* Convert explicit primary and secondary D-pad directions into a camera-relative yaw angle. */
#include <psz_stage_v5.h>

u16 PlayerActor_GetDirHeadingYawV5(void *actor_ctx, s32 primary_dir, s32 secondary_dir)
{
    StageZoneMgrV5 *zone_mgr = g_StageZoneMgrV5;

    if (zone_mgr) {
        void *cam_obj = zone_mgr->zones[zone_mgr->active_zone_idx];
        if (cam_obj) {
            u32 cam_yaw = PLAYER_V5_CALL_CAM_YAW(cam_obj);
            switch (primary_dir) {
            case PLAYER_V5_DIR_RIGHT:
                if (secondary_dir == PLAYER_V5_DIR_UP)
                    cam_yaw -= PLAYER_V5_CAM_OFF_UP_RIGHT;
                else if (secondary_dir == PLAYER_V5_DIR_DOWN)
                    cam_yaw -= PLAYER_V5_CAM_OFF_DN_RIGHT;
                else
                    cam_yaw -= PLAYER_V5_CAM_OFF_RIGHT;
                return cam_yaw;
            case PLAYER_V5_DIR_LEFT:
                if (secondary_dir == PLAYER_V5_DIR_UP)
                    cam_yaw -= PLAYER_V5_CAM_OFF_UP_LEFT;
                else if (secondary_dir == PLAYER_V5_DIR_DOWN)
                    cam_yaw -= PLAYER_V5_CAM_OFF_DN_LEFT;
                else
                    cam_yaw -= PLAYER_V5_CAM_OFF_LEFT;
                return cam_yaw;
            case PLAYER_V5_DIR_UP:
                cam_yaw = STAGE_V5_U16(cam_yaw - PLAYER_V5_CAM_OFF_UP);
                return cam_yaw;
            case PLAYER_V5_DIR_DOWN:
                return cam_yaw;
            }
        }
    }
    return 0;
}
