// FUN_02099df8 - readable. matched: src/arm9/FUN_02099df8.c
/* Return the record table pointer for category 0..4 from the optional NpcDataMgr slot table, or 0. */
#include <psz_net_ext.h>

NpcSlotRecord *NpcDataMgr_GetSlotTablePtr(NpcDataMgr *mgr, s32 category_idx)
{
    NpcDataSlotMeta *meta_tbl = mgr->slot_meta;

    if (meta_tbl && category_idx >= 0 && category_idx < NPC_SLOT_COUNT)
        return meta_tbl[category_idx].table_ptr;
    return 0;
}
