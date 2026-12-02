// FUN_0209c2c8 - readable. matched: src/arm9/FUN_0209c2c8.c
/* Roll a weighted slot index [0..max_slots] from the active stage-difficulty probability row. */
#include <psz_world_fx.h>

s32 LootDropMgr_RollWeightedSlot(u8 (*prob_table)[4], s32 max_slots)
{
    u8 *weight_row = prob_table[LootDropMgr_GetStageDiffIndex()];
    s32 weight_sum = 0;
    u32 roll_val;
    s32 slot_idx;

    if (max_slots < LOOT_ARMOR_MAX_SLOTS) {
        for (slot_idx = 0; slot_idx <= max_slots; slot_idx++)
            weight_sum += weight_row[slot_idx];
    } else
        weight_sum = LOOT_PERCENT_BASE;
    roll_val = LootDrop_RollPercent(weight_sum);
    for (slot_idx = 0; slot_idx <= max_slots; slot_idx++) {
        if (slot_idx == LOOT_ARMOR_MAX_SLOTS)
            return LOOT_ARMOR_MAX_SLOTS;
        if (roll_val < weight_row[slot_idx])
            return slot_idx;
    }
    return 0;
}
