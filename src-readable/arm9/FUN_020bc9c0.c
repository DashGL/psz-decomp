// FUN_020bc9c0 - readable. matched: src/arm9/FUN_020bc9c0.c
/* Compute the rounded 2D fixed-point cross product (lhs.x * rhs.y - lhs.y * rhs.x). */
#include <psz_engine_v2.h>

void Vec2Fx_Cross(fx32 *out_cross, const Vec2Fx32 *lhs, const Vec2Fx32 *rhs)
{
    s64 term_a = ENG2_MUL64(lhs->x, rhs->y);
    s64 term_b = ENG2_MUL64(lhs->y, rhs->x);

    *out_cross = ENG2_FX_ROUND(term_a) - ENG2_FX_ROUND(term_b);
}
