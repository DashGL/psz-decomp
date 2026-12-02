// FUN_0205c8cc - readable. matched: src/arm9/FUN_0205c8cc.c
// Normalize a fixed-point 3D vector using the DS hardware divider and sqrt units.
#include <nitro_sdk.h>

void VEC_Normalize(const VecFx32 *src, VecFx32 *dst)
{
    fx64 len_sq;
    fx32 root;

    len_sq = (fx64)src->x * src->x;
    len_sq += (fx64)src->y * src->y;
    len_sq += (fx64)src->z * src->z;

    REG_DIVCNT = DIVCNT_MODE_64_64;
    REG_DIV_NUMER = (1ULL << 56);
    REG_DIV_DENOM = len_sq;

    REG_SQRTCNT = SQRTCNT_MODE_64;
    REG_SQRT_PARAM_NV = len_sq << 2; // non-volatile write matches NitroSDK schedule

    CP_WaitSqrt();
    root = REG_SQRT_RESULT;

    CP_WaitDiv();
    len_sq = REG_DIV_RESULT * root;

    dst->x = (fx32)((len_sq * src->x + (1LL << 44)) >> 45);
    dst->y = (fx32)((len_sq * src->y + (1LL << 44)) >> 45);
    dst->z = (fx32)((len_sq * src->z + (1LL << 44)) >> 45);
}
