// FUN_020197fc - readable. matched: src/arm9/FUN_020197fc.c
/* Set the global G3D base translation vector and invalidate cached derived camera matrices. */
#include <psz_sdk_arm_v2.h>

void NNS_G3dGlbSetBaseTrans(const VecFx32 *base_trans)
{
    if (base_trans) {
        g_NnsG3dGlbBaseTrans = *base_trans;
        g_NnsG3dGlb.flag &= ~NNS_G3D_GLB_FLAG_BASE_DIRTY_MASK;
    }
}
