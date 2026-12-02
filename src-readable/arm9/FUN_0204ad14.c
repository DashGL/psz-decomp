// FUN_0204ad14 - readable. matched: src/arm9/FUN_0204ad14.c
/* Compute the shifted XZ squared distance between the active stage camera and a world point. */
#include <psz_stage_v5.h>

s32 FxMgr_CalcCamPointDistSqV5(void *mgr_ctx, VecFx32 *world_pt)
{
    VecFx32 cam_pos;
    FxZoneMgrV5 *zone_mgr;

    STAGE_V5_ZERO_BYTES(&cam_pos, sizeof(cam_pos));
    zone_mgr = FX_V5_GET_ZONE_MGR();
    if (zone_mgr) {
        FxCamObjV5 *cam = zone_mgr->cams[zone_mgr->active_idx];
        if (cam) {
            VecFx32 eye_copy = cam->eye_pos;
            VecFx32_CopyRawV5(&cam_pos, &eye_copy);
        }
    }
    {
        s32 dx = FX_V5_VOL_X_DIFF(cam_pos, *world_pt);
        s32 dz = cam_pos.z - world_pt->z;
        if (dx < 0)
            dx *= -1;
        if (dz < 0)
            dz *= -1;
        return (dx >> FX_V5_DIST_SHIFT) * (dx >> FX_V5_DIST_SHIFT)
            + (dz >> FX_V5_DIST_SHIFT) * (dz >> FX_V5_DIST_SHIFT);
    }
}
