// FUN_0209e0b0 - readable. matched: src/arm9/FUN_0209e0b0.c
/* Resolve an item description entry via the primary text table or fallback archive. */
#include <psz_ui_v3.h>

void *ItemDesc_LookupEntry(const ItemDescKey *desc)
{
    if (g_TextTableMgr) {
        s32 bank_id = ItemDesc_ResolveBankId(desc);
        s32 entry_idx = bank_id == ITEM_DESC_BANK_MAG ? desc->tier_id : desc->item_id;

        if (bank_id >= 0) {
            TextTableMgr *mgr = g_TextTableMgr;

            if (mgr->primary_table)
                return TextTable_LookupEntry(mgr->primary_table, bank_id, entry_idx);
            return TextTableMgr_LookupArchive(mgr, bank_id, entry_idx);
        }
    }
    return 0;
}
