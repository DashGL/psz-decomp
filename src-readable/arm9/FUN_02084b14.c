// FUN_02084b14 - readable. matched: src/arm9/FUN_02084b14.c
/* Search the 8-entry signed lookup table for target_val, returning its index or -1. */
#include <psz_save.h>

extern s8 g_ItemLookupTable[];

s32 SaveItem_FindTableIndex(s32 target_val)
{
    s32 idx;

    for (idx = 0; idx < ITEM_LOOKUP_COUNT; idx++)
        if (target_val == g_ItemLookupTable[idx])
            return idx;
    return AREA_ROOM_NONE;
}
