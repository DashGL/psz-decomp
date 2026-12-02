// FUN_02099978 - readable. matched: src/arm9/FUN_02099978.c
/* Fill primary (+0x00) and secondary (+0x05) category bytes from lookup tables for index 0..4. */
#include <psz_net_ext.h>

extern u8 g_NpcCategoryPrimaryTable[];
extern u8 g_NpcCategorySecondaryTable[];

s32 NpcDataMgr_ReadCategoryPair(NpcDataMgr *mgr, NpcCategoryPairOut *out_pair, s32 category_idx)
{
    if (category_idx >= 0 && category_idx < NPC_SLOT_COUNT) {
        out_pair->primary_id = g_NpcCategoryPrimaryTable[category_idx];
        out_pair->secondary_id = g_NpcCategorySecondaryTable[category_idx];
        return 1;
    }
    return 0;
}
