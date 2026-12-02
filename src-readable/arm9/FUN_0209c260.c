// FUN_0209c260 - readable. matched: src/arm9/FUN_0209c260.c
/* Roll an inclusive random loot value using the base or alternate minimum bound for a 1-based entry. */
#include <psz_ui_v3.h>

u32 LootDrop_RollRange(LootRangeTable *table, s32 range_idx, s32 use_alt)
{
    LootRangeEntry *entry = &table->entries[range_idx - 1];
    u32 min_bound = use_alt ? entry->alt_min : entry->base_min;

    return min_bound + LootDrop_RollPercent(entry->max_val - min_bound + 1);
}
