// FUN_02099d78 - readable. matched: src/arm9/FUN_02099d78.c
/* Return the category scale word at +0x28 for index 0..4, or 1 if out of bounds. */
#include <psz_net_ext.h>

u32 NpcDataMgr_GetCategoryScale(NpcDataMgr *mgr, s32 category_idx)
{
    if (category_idx >= 0 && category_idx < NPC_SLOT_COUNT)
        return NET_EXT_DATA_SCALE_AT(mgr, category_idx);
    return 1;
}
