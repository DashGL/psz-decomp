// FUN_0209e1a8 - readable. matched: src/arm9/FUN_0209e1a8.c
/* Look up a 1-based category-6 text entry from the global text table manager base table. */
#include <psz_ui_v3.h>

void *TextTableMgr_LookupCategory6(s32 one_based_idx)
{
    TextTableMgr *mgr = g_TextTableMgr;

    if (mgr && mgr->base_table && one_based_idx >= ITEM_DESC_CAT6_MIN_IDX && one_based_idx < ITEM_DESC_CAT6_MAX_IDX)
        return TextTable_LookupEntry(mgr->base_table, ITEM_DESC_PRIMARY_BANK_CAT, one_based_idx - 1);
    return 0;
}
