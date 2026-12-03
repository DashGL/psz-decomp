// FUN_0201982c - readable. matched: src/arm9/FUN_0201982c.c
/* Set the global G3D base scale vector and invalidate cached derived camera matrices. */
#include <psz_sdk_arm_v2.h>

void NNS_G3dGlbSetBaseScale(const VecFx32 *base_scale)
{
    if (base_scale) {
        g_NnsG3dGlbBaseScale = *base_scale;
        g_NnsG3dGlb.flag &= ~NNS_G3D_GLB_FLAG_BASE_DIRTY_MASK;
    }
}
