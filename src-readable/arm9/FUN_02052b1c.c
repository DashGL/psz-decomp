// FUN_02052b1c - readable. matched: src/arm9/FUN_02052b1c.c
/* Compute the rounded fixed-point squared length (x^2 + y^2) of a 2D vector. */
#include <psz_gameplay_v2.h>

void CombatFx_Vec2SqLenFx(u32 *out_sqlen, Vec2Fx32 *vec)
{
    s64 vy = vec->y;
    s64 vx = vec->x;
    *out_sqlen = GP2_FX_SQR_ROUND(vx) + GP2_FX_SQR_ROUND(vy);
}
