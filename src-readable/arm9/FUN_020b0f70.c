// FUN_020b0f70 - readable. matched: src/arm9/FUN_020b0f70.c
/* Compute the signed yaw angle from a projectile's negated origin vector relative to the +Z reference axis. */
#include <psz_ui_v6.h>

s32 StageProjFx_CalcOriginYaw(StageProjFxObj *proj)
{
    VecFx32 origin_pos;
    VecFx32 dir_vec;
    VecFx32 neg_vec;

    vec3_copy(&origin_pos, &proj->origin);
    neg_vec.x = -origin_pos.x;
    neg_vec.y = -origin_pos.y;
    neg_vec.z = -origin_pos.z;
    dir_vec = neg_vec;
    if (dir_vec.x || dir_vec.y || dir_vec.z)
        VEC_Normalize(&dir_vec, &dir_vec);
    if (!(g_ProjRefAxisInitFlags[1] & 1u)) {
        g_ProjRefAxisTable[4] = 0;
        g_ProjRefAxisTable[5] = 0;
        g_ProjRefAxisTable[6] = STAGE_PROJ_REF_AXIS_Z;
        g_ProjRefAxisInitFlags[1] |= 1u;
    }
    {
        VecFx32 cross_vec;
        s32 yaw_angle = UiV6_FxAcosIdx(VEC_DotProduct(&g_ProjRefAxisZ, &dir_vec));

        VEC_CrossProduct(&g_ProjRefAxisZ, &dir_vec, &cross_vec);
        if (cross_vec.y < 0)
            yaw_angle = UIV6_TO_U16(STAGE_PROJ_FULL_CIRCLE - yaw_angle);
        return yaw_angle;
    }
}
