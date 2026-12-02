// FUN_020bf62c - readable. matched: src/arm9/FUN_020bf62c.c
/* Compute the rounded 2D fixed-point dot product (lhs.x * rhs.x + lhs.y * rhs.y). */
#include <psz_engine_v2.h>

fx32 Vec2Fx_Dot(const Vec2Fx32 *lhs, const Vec2Fx32 *rhs)
{
    s64 prod_x = ENG2_MUL64(lhs->x, rhs->x);
    s64 prod_y = ENG2_MUL64(lhs->y, rhs->y);

    return ENG2_FX_ROUND(prod_x) + ENG2_FX_ROUND(prod_y);
}
