// FUN_020149f8 - readable. matched: src/arm9/FUN_020149f8.c
/* Multiply two 2x3 fixed-point affine matrices (out = lhs * rhs), safely handling out == rhs aliasing. */
#include <psz_sdk_arm_v3.h>

void NNSi_G2dMtx23Mul(const NnsV3G2dMtx23 *lhs, const NnsV3G2dMtx23 *rhs, NnsV3G2dMtx23 *out)
{
    NnsV3G2dMtx23 scratch;
    NnsV3G2dMtx23 *dst;

    if (out == rhs)
        dst = &scratch;
    else
        dst = out;
    dst->m[0] = SDK_V3_S32((SDK_V3_S64(lhs->m[0]) * rhs->m[0] + SDK_V3_S64(lhs->m[1]) * rhs->m[2]) >> FX32_SHIFT);
    dst->m[1] = SDK_V3_S32((SDK_V3_S64(lhs->m[0]) * rhs->m[1] + SDK_V3_S64(lhs->m[1]) * rhs->m[3]) >> FX32_SHIFT);
    dst->m[2] = SDK_V3_S32((SDK_V3_S64(lhs->m[2]) * rhs->m[0] + SDK_V3_S64(lhs->m[3]) * rhs->m[2]) >> FX32_SHIFT);
    dst->m[3] = SDK_V3_S32((SDK_V3_S64(lhs->m[2]) * rhs->m[1] + SDK_V3_S64(lhs->m[3]) * rhs->m[3]) >> FX32_SHIFT);
    dst->m[4] = SDK_V3_S32((SDK_V3_S64(lhs->m[4]) * rhs->m[0] + SDK_V3_S64(lhs->m[5]) * rhs->m[2]) >> FX32_SHIFT) + rhs->m[4];
    dst->m[5] = SDK_V3_S32((SDK_V3_S64(lhs->m[4]) * rhs->m[1] + SDK_V3_S64(lhs->m[5]) * rhs->m[3]) >> FX32_SHIFT) + rhs->m[5];
    if (dst == &scratch)
        *out = scratch;
}
