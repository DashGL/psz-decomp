// FUN_0209adfc - readable. matched: src/arm9/FUN_0209adfc.c
/* Roll each weighted item within a packed loot-table slice, applying quest and rare drop rate multipliers. */
#include <psz_ui_v5.h>

s32 LootTable_RollPackedRange(LootDropTable *table, s32 packed_id, void *out_item)
{
    u16 *weights_base = table->weights;
    u16 *cur_weight = weights_base + (packed_id & LOOT_PACKED_OFFSET_MASK);
    u16 *end_weight = cur_weight + ((packed_id >> LOOT_PACKED_COUNT_SHIFT) & LOOT_PACKED_COUNT_MASK);
    s32 rate_mult;
    s32 is_rare = UI_PACKED_RARE_BIT(packed_id);

    if (UI_IS_NONZERO(is_rare)) {
        s32 quest_bonus = QuestMgr_GetDropRateBonus(QuestMgr_GetInstance());
        rate_mult = quest_bonus * (g_LootDropMgr ? g_LootDropMgr->rare_rate_scale : 0);
    } else
        rate_mult = LOOT_WEIGHT_FACTOR_DEFAULT;
    for (; cur_weight < end_weight; cur_weight++) {
        u32 weight = *cur_weight;
        s32 rolled_hit = UI_ROLL_BELOW(LootRng_NextBounded(LOOT_WEIGHT_ROLL_MAX), weight * rate_mult);
        if (UI_IS_NONZERO(rolled_hit)) {
            ItemDesc_CopyFromRaw(out_item, &table->items[UI_PTR_DIFF_HALF(cur_weight, weights_base)]);
            return 1;
        }
    }
    return 0;
}
