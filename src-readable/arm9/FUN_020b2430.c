// FUN_020b2430 - readable. matched: src/arm9/FUN_020b2430.c
/* Reset the entry count to zero across all three room tier buckets. */
#include <psz_shop_ui.h>

void RoomTierBuckets_Clear(RoomTierBuckets *tiers)
{
    int tier_idx;

    for (tier_idx = 0; tier_idx < ROOM_TIER_COUNT; tier_idx++)
        tiers->tiers[tier_idx].count = 0;
}
