// FUN_02090f74 - readable. matched: src/arm9/FUN_02090f74.c
/* Project the active camera or local player world position into 2D minimap short coordinates. */
#include <psz_ui_v7.h>

void Minimap_ProjectCameraPos(s16 *out_xy, s32 unused_arg, s32 map_scale, s32 map_flags)
{
    VecFx32 cam_pos;
    VecFx32 ply_pos;
    VecFx32 src_pos;
    UIV7_VOLATILE_S32_DECL(keep_height);
    s16 proj_cam[2];
    s16 proj_ply[2];
    MinimapCameraMgr *cam_mgr;

    out_xy[0] = 0;
    out_xy[1] = 0;
    cam_mgr = g_MinimapCameraMgr;
    if (cam_mgr) {
        s32 cam_mode = cam_mgr->active_mode;
        MinimapCameraSlot *cam_slot = cam_mgr->slots[cam_mode];
        if (cam_slot) {
            MinimapPlayerTarget *ply_target = UIV7_AS_PTR(MinimapPlayerTarget, g_LocalPlayerStatus);
            u16 cam_yaw = cam_slot->cam_yaw;
            if (cam_mode == MINIMAP_CAM_MODE_FREE || !ply_target) {
                s32 adj_height;
                src_pos = cam_slot->focus_pos;
                UiV7_Vec3Copy(&cam_pos, &src_pos);
                adj_height = cam_slot->cam_height - MINIMAP_CAM_Y_OFFSET;
                Minimap_ProjectWorldTo2D(proj_cam, &cam_pos, cam_yaw, map_scale, adj_height, (keep_height = adj_height, map_flags));
                out_xy[0] = proj_cam[0];
                out_xy[1] = proj_cam[1];
            } else {
                UiV7_Vec3Copy(&ply_pos, &ply_target->position);
                Minimap_ProjectWorldTo2D(proj_ply, &ply_pos, cam_yaw, map_scale, UIV7_TO_S32(g_FxZeroConst), map_flags);
                out_xy[0] = proj_ply[0];
                out_xy[1] = proj_ply[1];
            }
        }
    }
}
