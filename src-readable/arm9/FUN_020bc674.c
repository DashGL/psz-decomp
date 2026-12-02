// FUN_020bc674 - readable. matched: src/arm9/FUN_020bc674.c
/* Compute the 2D Euclidean magnitude of a Vec2Fx32 using the DS hardware CP_SQRT unit. */
#include <psz_engine.h>

fx32 Vec2Fx32_Mag(Vec2Fx32 *vec)
{
    s64 sq_sum = ENGINE_S64_SQ(vec->x);

    sq_sum += ENGINE_S64_SQ(vec->y);
    REG_SQRTCNT = SQRTCNT_MODE_64;
    REG_SQRT_PARAM_S64 = sq_sum << 2;
    CP_WaitSqrt();
    return (REG_SQRT_RESULT + 1) >> 1;
}
