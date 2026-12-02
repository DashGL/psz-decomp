// FUN_020b247c - readable. matched: src/arm9/FUN_020b247c.c
/* Pick a random non-empty tier bucket and return a random room ID from it, or -1. */
#include <psz_shop_ui.h>

int RoomTierBuckets_PickRandom(RoomTierBuckets *tiers)
{
    int non_empty[ROOM_TIER_COUNT];
    int num_ready = 0;
    int tier_idx;

    for (tier_idx = 0; tier_idx < ROOM_TIER_COUNT; tier_idx++) {
        if (tiers->tiers[tier_idx].count > 0) {
            non_empty[num_ready] = tier_idx;
            num_ready++;
        }
    }
    if (num_ready) {
        int picked = non_empty[AreaGen_RandBounded(num_ready)];

        if (picked >= 0 && picked < ROOM_TIER_COUNT)
            return RoomBucket_PickRandom(&tiers->tiers[picked]);
    }
    return ROOM_TAG_NONE;
}
