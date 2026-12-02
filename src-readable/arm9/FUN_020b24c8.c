// FUN_020b24c8 - readable. matched: src/arm9/FUN_020b24c8.c
/* Remove the first matching room ID found across the three non-empty tier buckets. */
#include <psz_ui_v2.h>

void RoomTierSet_RemoveRoom(RoomTierSet *tier_set, u32 room_id)
{
    s32 tier_idx;

    for (tier_idx = 0; tier_idx < ROOM_TIER_TOTAL; tier_idx++) {
        RoomBucket *bucket = &tier_set->tiers[tier_idx];

        if (bucket->count > 0 && RoomBucket_Remove(bucket, room_id))
            break;
    }
}
