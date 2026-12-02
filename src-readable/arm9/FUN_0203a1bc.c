// FUN_0203a1bc - readable. matched: src/arm9/FUN_0203a1bc.c
/* Compute the rounded fx32 squared magnitude (x*x + y*y) of a 2D vector. */
#include <psz_player.h>

u32 Vec2Fx32_MagSq(const Vec2Fx32 *vec)
{
    s64 vy = vec->y;
    s64 vx = vec->x;

    return Fx32_SqRound(vx) + Fx32_SqRound(vy);
}
