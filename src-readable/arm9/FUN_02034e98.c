// FUN_02034e98 - readable. matched: src/arm9/FUN_02034e98.c
/* Scale both components of a 2D fixed-point vector by an fx32 factor with rounding. */
#include <psz_stage_v2.h>

void Vec2Fx32_Scale(Vec2Fx32 *vec, fx32 factor)
{
    vec->x = STAGE_V2_FX_MUL_ROUND(vec->x, factor);
    vec->y = STAGE_V2_FX_MUL_ROUND(vec->y, factor);
}
