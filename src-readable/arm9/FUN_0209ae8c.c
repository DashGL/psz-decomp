// FUN_0209ae8c - readable. matched: src/arm9/FUN_0209ae8c.c
/* Tag a world event range slot with mode 4 and roll an inclusive random value in [min_val, max_val]. */
#include <psz_net_ext.h>

void WorldEventRange_Roll(WorldEventRangeSlot *range_slot, u32 min_val, u32 max_val)
{
    range_slot->tag = WORLD_EVENT_RANGE_TAG;
    range_slot->rolled_value = min_val + WorldRng_NextBounded(max_val - min_val + 1);
}
