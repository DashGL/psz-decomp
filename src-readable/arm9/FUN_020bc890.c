// FUN_020bc890 - readable. matched: src/arm9/FUN_020bc890.c
/* Return the pointer to the embedded polygon table at offset +0x28 of a SpatialTree. */
#include <psz_engine_ext.h>

void *SpatialTree_GetPolyOffset(SpatialTree *tree)
{
    return tree->poly_table;
}
