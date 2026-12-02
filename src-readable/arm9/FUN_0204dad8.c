// FUN_0204dad8 - readable. matched: src/arm9/FUN_0204dad8.c
/* Return whether an item slot's stack count meets or exceeds a threshold. */
#include <psz_stage_v3.h>

s32 BattleItem_MeetsStackCount(void *item_slot, s32 threshold)
{
    s32 enough = 0;
    if (SaveItem_GetStackCountV3(item_slot) >= threshold)
        enough = 1;
    return enough;
}
