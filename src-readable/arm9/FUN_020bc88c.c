// FUN_020bc88c - readable. matched: src/arm9/FUN_020bc88c.c
/* Return the polygon count stored at offset +0x3c of a SpatialTree. */
#include <psz_engine_ext.h>

s32 SpatialTree_GetPolyCount(SpatialTree *tree)
{
    return tree->poly_count;
}
