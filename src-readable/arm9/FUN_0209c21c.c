// FUN_0209c21c - readable. matched: src/arm9/FUN_0209c21c.c
/* Roll 5 stage/difficulty percentage chances into out_mask and return the hit count. */
#include <psz_world_fx.h>

s32 LootDropMgr_RollBonusMask(LootDropMgr *drop_mgr, u32 *out_mask)
{
    s32 hit_cnt;
    s32 slot_idx;
    u8 *rate_row;

    *out_mask = 0;
    rate_row = drop_mgr->bonus_rates[LootDropMgr_GetStageDiffIndex(drop_mgr)];
    hit_cnt = 0;
    for (slot_idx = 0; slot_idx < LOOT_BONUS_SLOT_COUNT; slot_idx++) {
        if (LootDrop_RollPercent(LOOT_PERCENT_BASE) < rate_row[slot_idx]) {
            *out_mask |= (1u << slot_idx);
            hit_cnt++;
        }
    }
    return hit_cnt;
}
