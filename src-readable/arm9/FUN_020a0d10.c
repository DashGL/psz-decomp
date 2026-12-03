// FUN_020a0d10 - readable. matched: src/arm9/FUN_020a0d10.c
/* Scan player inventory items to update the save catalog, attribute records, and peak total meseta counter. */
#include "psz_game_v8.h"

void SaveStats_SyncInventoryRecs(void)
{
    int item_count;
    G8ActionMgr *save_mgr = G8ActionMgr_Get();
    G8InventoryTable *inv_tbl = G8_INV_TABLE_OF(save_mgr);
    int item_idx;
    item_count = inv_tbl->item_count;
    for (item_idx = 0; item_idx < item_count; item_idx++) {
        G8InventoryItemRaw *item = G8_AS_INV_ITEM_RAW(G8ActionMgr_LookupEntry(inv_tbl, item_idx));
        if (G8Item_CheckCategory(item, 0)) {
            int attr_idx;
            G8SaveTitleSub *title_sub = G8_SAVE_TITLE_SUB(G8SaveMgr_GetStats(G8ActionMgr_Get()));
            G8SaveCatalog_RegisterItem(title_sub->item_catalog, item);
            if (item->item_sub != 17) {
                for (attr_idx = 1; attr_idx < 6; attr_idx++) {
                    int attr_val = 0;
                    G8SaveTitleSub *rec_sub;
                    switch (attr_idx) {
                    case 1: attr_val = (item->word_04 & 0x1fc0000) >> 18; break;
                    case 2: attr_val = (item->word_04 & 0x3f800) >> 11; break;
                    case 3: attr_val = (item->word_04 & 0x7f0) >> 4; break;
                    case 4: attr_val = ((item->word_08 & G8_AS_S32(0xfe000000)) >> 25) & 0x7f; break;
                    case 5: attr_val = (item->word_08 & 0x1fc0000) >> 18; break;
                    }
                    rec_sub = G8_SAVE_TITLE_SUB(G8SaveMgr_GetStats(G8ActionMgr_Get()));
                    G8SaveStats_RecordAttrMax(rec_sub->attr_records, 8, attr_val);
                }
            }
        }
    }
    {
        G8PlayerProfile *profile;
        G8SaveStatsBlock *stats_blk;
        u32 total_meseta;
        save_mgr = G8ActionMgr_Get();
        profile = G8ActionMgr_GetLocalSlot(save_mgr);
        stats_blk = G8SaveMgr_GetStats(save_mgr);
        total_meseta = stats_blk->extra_meseta + (profile->meseta + profile->bank_meseta);
        stats_blk = G8SaveMgr_GetStats(G8ActionMgr_Get());
        if (total_meseta > stats_blk->title_sub.max_meseta)
            stats_blk->title_sub.max_meseta = total_meseta;
    }
}
