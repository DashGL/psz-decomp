// FUN_02084e9c - readable. matched: src/arm9/FUN_02084e9c.c
/* Destroy or detach a party member's actor, clear the slot ID, and decrement active member count. */
#include <psz_gameplay_v5.h>

s32 PartyMgr_RemoveMember(s32 slot_idx)
{
    PartyManagerHeader *mgr = g_PartyMgr;

    if (mgr && slot_idx >= 0 && slot_idx < PARTY_MAX_SLOTS) {
        s32 byte_off = PARTY_SLOT_STRIDE * slot_idx;
        void *member_actor = GP5_PARTY_SLOT_AT(mgr, byte_off)->actor;

        if (member_actor) {
            if (mgr->local_peer_id == GP5_PARTY_SLOT_AT(mgr, byte_off)->peer_id)
                PlayerActor_DestroyLocal();
            else
                PlayerActor_DestroyRemote(member_actor);
            GP5_PARTY_SLOT_AT(g_PartyMgr, byte_off)->actor = 0;
            GP5_PARTY_SLOT_AT(g_PartyMgr, byte_off)->role_state = 0;
        }
        GP5_PARTY_SLOT_AT(g_PartyMgr, byte_off)->peer_id = -1;
        mgr = g_PartyMgr;
        if (!GP5_PARTY_SLOT_AT(mgr, byte_off)->paused)
            mgr->active_count--;
        return 1;
    }
    return 0;
}
