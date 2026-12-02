// FUN_020b245c - readable. matched: src/arm9/FUN_020b245c.c
/* Sum the available free exits across all three room-generator tier buckets. */
#include <psz_ui_v2.h>

u32 RoomTierSet_CountAllFreeExits(RoomTierSet *tier_set, void *room_table)
{
    u32 total_free = 0;
    s32 tier_idx;

    for (tier_idx = 0; tier_idx < ROOM_TIER_TOTAL; tier_idx++)
        total_free += RoomBucket_CountFreeExits(&tier_set->tiers[tier_idx], room_table);
    return total_free;
}
