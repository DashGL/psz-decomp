// FUN_0203b844 - readable. matched: src/arm9/FUN_0203b844.c
/* Copy the player's four party slot IDs into the global byte map, clamping invalid IDs to -1. */
#include <psz_stage_ext.h>

s8 *PlayerActor_BuildSlotMap(PlayerActorExt *actor)
{
    s32 slot_idx;
    for (slot_idx = 0; slot_idx < PLAYER_PARTY_SLOT_COUNT; slot_idx++) {
        s32 member_id = actor->party_slot_ids[slot_idx];
        if (member_id >= 0 && member_id <= PLAYER_PARTY_SLOT_MAX)
            g_PlayerSlotMapBuf[slot_idx] = member_id;
        else
            g_PlayerSlotMapBuf[slot_idx] = -1;
    }
    return g_PlayerSlotMapBuf;
}
