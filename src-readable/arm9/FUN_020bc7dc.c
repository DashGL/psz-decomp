// FUN_020bc7dc - readable. matched: src/arm9/FUN_020bc7dc.c
/* Return the tag field stored at word 3 of a SpatialQueryInfo record. */
#include <psz_engine_ext.h>

s32 SpatialQuery_GetTag(SpatialQueryInfo *info)
{
    return info->tag;
}
