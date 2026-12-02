// FUN_020bf938 - readable. matched: src/arm9/FUN_020bf938.c
/* Test whether two 2D circles overlap and optionally compute their separation vector. */
#include <psz_engine_v5.h>

s32 Col2D_TestCircleCircle(const Col2dCircle *circle_a, const Col2dCircle *circle_b,
                           Vec2Fx *out_sep)
{
    fx32 radius_sum = circle_a->radius + circle_b->radius;
    fx32 dx = circle_a->center.x - circle_b->center.x;
    fx32 dy = circle_a->center.y - circle_b->center.y;
    fx32 dist_sq = ENG5_FX_MUL(dx, dx) + ENG5_FX_MUL(dy, dy);
    fx32 dist_len;
    Vec2Fx push_vec;

    if (dist_sq > ENG5_FX_MUL(radius_sum, radius_sum))
        return 0;
    if (!out_sep)
        return 1;
    dist_len = FX_Sqrt(dist_sq);
    if (Math_AbsS32(dist_len) <= COL2D_HIT_DIST_THRESHOLD) {
        push_vec.x = FX32_ONE;
        push_vec.y = 0;
    } else {
        push_vec.x = dx;
        push_vec.y = dy;
    }
    Vec2_Normalize(&push_vec);
    Vec2_ScaleFx(&push_vec, radius_sum - dist_len);
    out_sep->x = push_vec.x;
    out_sep->y = push_vec.y;
    return 1;
}
