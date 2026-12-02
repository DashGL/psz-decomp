// FUN_020b2444 - readable. matched: src/arm9/FUN_020b2444.c
/* Push a room ID into the room bucket for the specified tier when tier is in 0..2. */
#include <psz_ui_v2.h>

void RoomTierSet_AddToTier(RoomTierSet *tier_set, s32 tier_idx, u32 room_id)
{
    if (tier_idx >= 0 && tier_idx <= ROOM_TIER_MAX_IDX)
        RoomBucket_Push(&tier_set->tiers[tier_idx], room_id);
}
