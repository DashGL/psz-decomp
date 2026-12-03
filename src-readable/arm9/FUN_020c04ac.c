// FUN_020c04ac - readable. matched: src/arm9/FUN_020c04ac.c
/* Test overlap between two 2D collision bodies and compute mass-weighted separation vectors. */
#include "psz_upper_v7.h"

s32 ColBody_ResolvePushOut(UpperColMassBody *body_a, UpperVec2 *out_push_a, UpperColMassBody *body_b, UpperVec2 *out_push_b)
{
    UpperVec2 sep_vec;
    s32 mass_a, mass_b;
    s32 scale_a, scale_b;
    if (UPPER7_BOTH_NONNULL(out_push_a, out_push_b)) {
        if (ColShape_TestPair(&body_a->shape, &body_b->shape, &sep_vec)) {
            mass_b = body_b->inv_mass;
            mass_a = body_a->inv_mass;
            if (mass_a == mass_b) {
                if (mass_a == UPPER_FX_MASS_INF) {
                    scale_a = 0;
                    scale_b = 0;
                } else {
                    scale_a = UPPER_FX_HALF;
                    scale_b = -UPPER_FX_HALF;
                }
            } else if (mass_a >= UPPER_FX_ONE || mass_b >= UPPER_FX_ONE) {
                if (mass_a < mass_b) {
                    scale_a = UPPER_FX_ONE;
                    scale_b = 0;
                } else {
                    scale_a = 0;
                    scale_b = -UPPER_FX_ONE;
                }
            } else if (Upper_AbsS32(UPPER7_WRAP_U32_SUM(mass_a, mass_b)) <= UPPER_FX_MASS_EPS) {
                scale_a = UPPER_FX_HALF;
                scale_b = -UPPER_FX_HALF;
            } else {
                scale_a = FX_Div(mass_b, UPPER7_WRAP_U32_SUM(mass_a, mass_b));
                scale_b = UPPER7_NEG_U32(FX_Div(mass_a, UPPER7_WRAP_U32_SUM(mass_a, mass_b)));
            }
            out_push_a->x = sep_vec.x;
            out_push_a->y = sep_vec.y;
            Vec2_ScaleFx(out_push_a, scale_a);
            out_push_b->x = sep_vec.x;
            out_push_b->y = sep_vec.y;
            Vec2_ScaleFx(out_push_b, scale_b);
            return 1;
        }
        return 0;
    }
    return ColShape_TestPair(&body_a->shape, &body_b->shape, 0) != 0;
}
