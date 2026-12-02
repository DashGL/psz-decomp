// FUN_02080330 - readable. matched: src/arm9/FUN_02080330.c
/* Align a status attachment's pitch/yaw angles to the active ResMgr camera and refresh rotation. */
#include <psz_gameplay_v2.h>

void StatusAttach_AlignToCamera(StatusAttachObj *attach)
{
    u8 mode_flags = attach->attach_flags;
    if (GP2_ENUM_TRUE_TEST(mode_flags & STATUS_ALIGN_CAM_ANY_MASK)) {
        ResMgrCamTable *res_mgr = g_ResMgrCamTable;
        if (res_mgr) {
            ResCamView *active_cam = res_mgr->cameras[res_mgr->active_cam_idx];
            if (active_cam) {
                if (GP2_ENUM_TRUE_TEST(mode_flags & STATUS_ALIGN_CAM_YAW_BIT))
                    attach->rot_x = GP2_WRAP_ANGLE_NEG(active_cam->rot_x);
                attach->rot_y = active_cam->rot_y;
                Gp2_EffectUpdateRotMtx(attach);
            }
        }
    }
}
