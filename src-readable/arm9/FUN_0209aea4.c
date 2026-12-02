// FUN_0209aea4 - readable. matched: src/arm9/FUN_0209aea4.c
/* Resolve a category and index in the active loot drop manager and materialize its item descriptor. */
#include <psz_ui_v5.h>

s32 LootDropMgr_ResolveCategoryItem(s32 cat_idx, s32 item_idx, void *out_item)
{
    if (LootDropMgr_IsReady()) {
        s32 flat_idx = LootTable_FlattenCategoryIndex(g_LootDropMgr, cat_idx, item_idx);
        if (flat_idx != LOOT_CATEGORY_INDEX_NONE) {
            LootCategoryRecord *rec = &g_LootDropMgr->category_records[flat_idx];
            LootDrop_MaterializeItem(&rec->raw_item, out_item, rec->extra_param);
            return 1;
        }
    }
    return 0;
}
