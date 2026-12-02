// FUN_020bf618 - readable. matched: src/arm9/FUN_020bf618.c
/* Compute component-wise 2D vector difference out = lhs - rhs using unsigned wrapping arithmetic. */
#include <psz_engine_ext.h>

void ColVec2_Sub(UVec2Ext *out_vec, const UVec2Ext *lhs, const UVec2Ext *rhs)
{
    out_vec->x = lhs->x - rhs->x;
    out_vec->y = lhs->y - rhs->y;
}
