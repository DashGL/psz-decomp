// FUN_0209a81c - readable. matched: src/arm9/FUN_0209a81c.c
/* Construct the loot drop manager, initializing its pending drop queue, rate scale, and category counters. */
#include <psz_ui_v5.h>

LootDropMgr *LootDropMgr_Ctor(LootDropMgr *mgr)
{
    LootPendingEntry *entry;
    s32 cat_idx;

    mgr->state = LOOT_MGR_STATE_IDLE;
    mgr->rare_rate_scale = LOOT_MGR_RARE_SCALE_DEFAULT;
    mgr->category_records = 0;
    Ui_MemZero(mgr->category_counts, LOOT_MGR_CAT_ARRAY_BYTES);
    mgr->reserved_18 = 0;
    entry = mgr->pending_drops;
    do {
        LootPendingEntry_Init(entry);
        entry++;
    } while (entry < &mgr->pending_drops[LOOT_MGR_PENDING_CAP]);
    mgr->pending_count = 0;
    mgr->active_table = 0;
    mgr->aux_a = 0;
    mgr->aux_b = 0;
    mgr->aux_c = 0;
    mgr->state = LOOT_MGR_STATE_LOAD;
    for (cat_idx = 0; cat_idx < LOOT_MGR_CAT_COUNT; cat_idx++)
        mgr->category_counts[cat_idx] = 0;
    mgr->max_rolls = LOOT_MGR_MAX_ROLLS_DEFAULT;
    return mgr;
}
