// FUN_0209ad88 - readable. matched: src/arm9/FUN_0209ad88.c
/* Roll a loot table entry across direct slot, tiered threshold table, fallback slot, and Meseta range. */
#include <psz_ui_v5.h>

s32 LootTable_RollEntry(LootDropTable *table, s32 slot_idx, void *out_item)
{
    u16 *direct_slot = table->direct_packed + slot_idx;
    u32 roll_val;
    LootTierEntry *tier, *tier_end;

    if (UI_PTR_LT(direct_slot, table->tier_entries) && LootTable_RollPackedRange(table, *direct_slot, out_item))
        return 1;
    roll_val = LootRng_NextBounded(LOOT_TIER_ROLL_MAX);
    tier = table->tier_entries;
    tier_end = tier + LOOT_TIER_ENTRY_COUNT;
    for (; tier < tier_end; tier++) {
        if (roll_val < tier->threshold) {
            if (LootTable_RollPackedRange(table, tier->packed_id, out_item))
                return 1;
            break;
        }
    }
    if (LootTable_RollPackedRange(table, table->fallback_packed, out_item))
        return 1;
    LootDrop_MakeMesetaRange(out_item, table->meseta_min, table->meseta_max);
    return 1;
}
