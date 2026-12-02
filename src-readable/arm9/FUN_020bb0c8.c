// FUN_020bb0c8 - readable. matched: src/arm9/FUN_020bb0c8.c
/* Return the discovered wireless parent descriptor at parent_idx, or NULL if out of range. */
#include <psz_engine.h>

void *Wireless_GetParentInfo(s32 parent_idx)
{
    s32 num_parents = g_WirelessMgr_D.parent_count;

    if (num_parents >= 1 && parent_idx >= 0 && parent_idx < num_parents)
        return g_WirelessParentList[parent_idx];
    return 0;
}
