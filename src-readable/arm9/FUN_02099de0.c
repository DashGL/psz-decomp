// FUN_02099de0 - readable. matched: src/arm9/FUN_02099de0.c
/* Return the entry count for category 0..4 from the optional NpcDataMgr slot table, or 0. */
#include <psz_net_ext.h>

u32 NpcDataMgr_GetSlotCount(NpcDataMgr *mgr, s32 category_idx)
{
    NpcDataSlotMeta *meta_tbl = mgr->slot_meta;

    if (meta_tbl && category_idx >= 0 && category_idx < NPC_SLOT_COUNT)
        return meta_tbl[category_idx].count;
    return 0;
}
