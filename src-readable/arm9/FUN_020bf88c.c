// FUN_020bf88c - readable. matched: src/arm9/FUN_020bf88c.c
/* Dispatch a pairwise 2D collision test across all 3x3 combinations of circle, AABB, and OBB shapes. */
#include "psz_upper_v7.h"

s32 ColShape_TestPair(UpperColShape *shape_a, UpperColShape *shape_b, void *out_disp)
{
    switch (shape_a->shape_type) {
    case 0:
        switch (shape_b->shape_type) {
        case 0:
            return ColTest_CircleCircle(shape_a->params, shape_b->params, out_disp);
        case 1:
            return ColTest_CircleAabb(shape_a->params, shape_b->params, out_disp);
        case 2:
            return ColTest_CircleObb(shape_a->params, shape_b->params, out_disp);
        default:
            return 0;
        }
    case 1:
        switch (shape_b->shape_type) {
        case 0:
            return ColTest_AabbCircle(shape_a->params, shape_b->params, out_disp);
        case 1:
            return ColTest_AabbAabb(shape_a->params, shape_b->params, out_disp);
        case 2:
            return ColTest_AabbObb(shape_a->params, shape_b->params, out_disp);
        default:
            return 0;
        }
    case 2:
        switch (shape_b->shape_type) {
        case 0:
            return ColTest_ObbCircle(shape_a->params, shape_b->params, out_disp);
        case 1:
            return ColTest_ObbAabb(shape_a->params, shape_b->params, out_disp);
        case 2:
            return ColTest_ObbObb(shape_a->params, shape_b->params, out_disp);
        default:
            return 0;
        }
    default:
        return 0;
    }
}
