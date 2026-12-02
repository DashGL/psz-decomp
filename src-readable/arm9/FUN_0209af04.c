// FUN_0209af04 - readable. matched: src/arm9/FUN_0209af04.c
/* Convert a (category, index) pair into a flat index across the loot manager's two category buckets. */
#include <psz_ui_v5.h>

s32 LootTable_FlattenCategoryIndex(LootDropMgr *mgr, s32 cat_idx, s32 item_idx)
{
    if (cat_idx >= 0 && cat_idx < LOOT_MGR_CAT_COUNT && item_idx >= 0 && item_idx < mgr->category_counts[cat_idx]) {
        s32 base_offset = 0;
        s32 bucket_idx = 0;

        for (; bucket_idx < cat_idx; bucket_idx++)
            base_offset += mgr->category_counts[bucket_idx];
        return base_offset + item_idx;
    }
    return LOOT_CATEGORY_INDEX_NONE;
}
