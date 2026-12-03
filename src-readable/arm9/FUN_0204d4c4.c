// FUN_0204d4c4 - readable. matched: src/arm9/FUN_0204d4c4.c
/* Compute an orbiting attachment's world position and orientation matrix around its owner and step its pitch angle. */
#define G9_USE_ARM_MTX_FULL
#include "psz_game_v9.h"

void OrbitTracker_ComputeTransform(G9OrbitTracker *tracker, VecFx32 *out_pos, MtxFx33 *out_orient)
{
    VecFx32 anchor_pos;
    MtxFx33 yaw_mtx, pitch_mtx, fixed_mtx, inv_mtx, combined_mtx;
    MtxFx43 wide_mtx, xform_mtx;
    s32 trig_idx;
    if (!G9Actor_GetEntityById(tracker->owner_id))
        return;
    trig_idx = (tracker->yaw_angle >> 4) * 2;
    G9Actor_GetBoneWorldPos(tracker->owner_id, &anchor_pos, &tracker->local_offset);
    G9Mtx_RotY33(&yaw_mtx, g_G9TrigTable[trig_idx], g_G9TrigTable[trig_idx + 1]);
    trig_idx = (tracker->pitch_angle >> 4) * 2;
    G9Mtx_RotY33(&pitch_mtx, g_G9TrigTable[trig_idx], g_G9TrigTable[trig_idx + 1]);
    G9Mtx_RotZ33(&fixed_mtx, g_G9OrbitalFixedTrig[0], g_G9OrbitalFixedTrig[1]);
    MTX_Inverse33(&fixed_mtx, &inv_mtx);
    MTX_Identity33_(&combined_mtx);
    MTX_Concat33(&combined_mtx, &pitch_mtx, &combined_mtx);
    MTX_Concat33(&combined_mtx, &inv_mtx, &combined_mtx);
    MTX_Concat33(&combined_mtx, &yaw_mtx, &combined_mtx);
    MTX_Copy33_(&combined_mtx, &wide_mtx);
    MTX_Identity43_(&xform_mtx);
    MTX_TransApply43(&xform_mtx, &xform_mtx, anchor_pos.x, anchor_pos.y, anchor_pos.z);
    MTX_Concat43(&xform_mtx, &wide_mtx, &xform_mtx);
    MTX_Identity33_(out_orient);
    MTX_Concat33(out_orient, &pitch_mtx, out_orient);
    MTX_Concat33(out_orient, &fixed_mtx, out_orient);
    MTX_Concat33(out_orient, &yaw_mtx, out_orient);
    if (tracker->spin_dir == G9_ORBIT_DIR_CW)
        tracker->pitch_angle += G9_ORBIT_ANGLE_STEP;
    else
        tracker->pitch_angle -= G9_ORBIT_ANGLE_STEP;
    out_pos->x = xform_mtx.m[3][0];
    out_pos->y = xform_mtx.m[3][1];
    out_pos->z = xform_mtx.m[3][2];
}
