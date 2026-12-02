// FUN_0203d388 - readable. matched: src/arm9/FUN_0203d388.c
/* Convert a primary D-pad direction and live secondary pad state into a camera-relative yaw angle. */
#include <psz_stage_v5.h>

u16 PlayerActor_GetInputHeadingYawV5(void *actor_ctx, s32 direction)
{
    StageZoneMgrV5 *zone_mgr = g_StageZoneMgrV5;

    if (zone_mgr) {
        void *cam_obj = zone_mgr->zones[zone_mgr->active_zone_idx];
        if (cam_obj) {
            u32 cam_yaw = PLAYER_V5_CALL_CAM_YAW(cam_obj);
            switch (direction) {
            case PLAYER_V5_DIR_RIGHT: {
                u32 heading;
                if (InputPad_IsHeldV5(PLAYER_V5_DIR_UP))
                    heading = cam_yaw - PLAYER_V5_CAM_OFF_UP_RIGHT;
                else if (InputPad_IsHeldV5(PLAYER_V5_DIR_DOWN))
                    heading = cam_yaw - PLAYER_V5_CAM_OFF_DN_RIGHT;
                else
                    heading = cam_yaw - PLAYER_V5_CAM_OFF_RIGHT;
                return STAGE_V5_U16(heading);
            }
            case PLAYER_V5_DIR_LEFT: {
                u32 heading;
                if (InputPad_IsHeldV5(PLAYER_V5_DIR_UP))
                    heading = cam_yaw - PLAYER_V5_CAM_OFF_UP_LEFT;
                else if (InputPad_IsHeldV5(PLAYER_V5_DIR_DOWN))
                    heading = cam_yaw - PLAYER_V5_CAM_OFF_DN_LEFT;
                else
                    heading = cam_yaw - PLAYER_V5_CAM_OFF_LEFT;
                return STAGE_V5_U16(heading);
            }
            case PLAYER_V5_DIR_UP:
                cam_yaw = STAGE_V5_U16(cam_yaw - PLAYER_V5_CAM_OFF_UP);
                return cam_yaw;
            case PLAYER_V5_DIR_DOWN:
                return STAGE_V5_U16(cam_yaw);
            }
        }
    }
    return 0;
}
