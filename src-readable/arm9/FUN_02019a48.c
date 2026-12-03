// FUN_02019a48 - readable. matched: src/arm9/FUN_02019a48.c
/* Accumulate a weighted 3D vector (or uniform identity ratio) during joint animation blending. */
#include <psz_sdk_arm_v2.h>

void NNSi_G3dBlendVecAdd(u32 *dst_vec, const u32 *src_vec, u32 blend_ratio, u32 is_unit_src)
{
    if (is_unit_src) {
        dst_vec[0] += blend_ratio;
        dst_vec[1] += blend_ratio;
        dst_vec[2] += blend_ratio;
    } else {
        dst_vec[0] += NNS_V2_S32(blend_ratio * src_vec[0]) >> FX32_SHIFT;
        dst_vec[1] += NNS_V2_S32(blend_ratio * src_vec[1]) >> FX32_SHIFT;
        dst_vec[2] += NNS_V2_S32(blend_ratio * src_vec[2]) >> FX32_SHIFT;
    }
}
