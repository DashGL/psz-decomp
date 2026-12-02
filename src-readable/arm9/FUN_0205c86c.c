// FUN_0205c86c - readable. matched: src/arm9/FUN_0205c86c.c
/* NitroSDK VEC_Mag: Euclidean length of a VecFx32 via the 64-bit sqrt unit. */
#include <nitro_sdk.h>

fx32 VEC_Mag(const VecFx32 *v)
{
    fx64 len_sq = (fx64)v->x * v->x;

    len_sq += (fx64)v->y * v->y;
    len_sq += (fx64)v->z * v->z;
    REG_SQRTCNT = SQRTCNT_MODE_64;
    REG_SQRT_PARAM_S64 = len_sq << 2;
    CP_WaitSqrt();
    return (fx32)(REG_SQRT_RESULT_U32 + 1) >> 1;
}
