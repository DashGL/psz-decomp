// FUN_02085880 - readable. matched: src/arm9/FUN_02085880.c
/* Check whether a party slot is active and present in the local player's current field area. */
#include <psz_gameplay_v5.h>

s32 PartyMgr_IsSlotInCurrentArea(s32 slot_idx)
{
    s32 local_area_key;

    if (g_PartyMgr && NetOnline_IsLocalArea(g_NetOnlineState) && slot_idx >= 0 && slot_idx < PARTY_MAX_SLOTS) {
        if (slot_idx == GP5_AS_PARTY_MGR(g_PartyMgr)->slots[slot_idx].peer_id)
            return 1;
    } else if (g_PartyMgr && slot_idx >= 0 && slot_idx < PARTY_MAX_SLOTS) {
        FieldArea_BuildKey(&local_area_key, &g_FieldGameState->area_state);
        if (slot_idx == GP5_AS_PARTY_MGR(g_PartyMgr)->slots[slot_idx].peer_id &&
            FieldArea_KeysEqual(GP5_AS_PARTY_MGR(g_PartyMgr)->slots[slot_idx].area_key, &local_area_key) &&
            GP5_AS_PARTY_MGR(g_PartyMgr)->slots[slot_idx].paused != 1)
            return 1;
    }
    return 0;
}
