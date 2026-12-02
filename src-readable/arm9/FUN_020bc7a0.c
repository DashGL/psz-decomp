// FUN_020bc7a0 - readable. matched: src/arm9/FUN_020bc7a0.c
/* Copy a pair of 2D corner vectors into the outer extent slots of a Bounds2DPairs structure. */
#include <psz_engine_ext.h>

void Bounds2D_CopyExtents(Bounds2DPairs *dst_bounds, const UVec2Ext *src_corners)
{
    dst_bounds->outer_min = src_corners[0];
    dst_bounds->outer_max = src_corners[1];
}
