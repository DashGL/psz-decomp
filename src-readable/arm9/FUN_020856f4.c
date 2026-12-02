// FUN_020856f4 - readable. matched: src/arm9/FUN_020856f4.c
/* Resolve an active non-paused party slot's area key, redirecting state-3 slots to the local peer. */
#include <psz_gameplay_v5.h>

u8 *PartyMgr_GetActivePeerArea(s32 slot_idx)
{
    PartyManagerHeader *mgr = g_PartyMgrUnk;

    if (mgr && slot_idx >= 0 && slot_idx < PARTY_MAX_SLOTS) {
        s32 byte_off = PARTY_SLOT_STRIDE * slot_idx;

        if (GP5_PARTY_SLOT_AT(mgr, byte_off)->peer_id == slot_idx &&
            GP5_PARTY_SLOT_AT(mgr, byte_off)->paused != 1) {
            if (GP5_PARTY_SLOT_AT(mgr, byte_off)->role_state == PARTY_PEER_STATE_REDIRECT) {
                s32 local_idx = mgr->local_peer_id;

                if (local_idx >= 0 && local_idx < PARTY_MAX_SLOTS)
                    return GP5_PARTY_AREA_KEY_AT(mgr, PARTY_SLOT_STRIDE * local_idx);
            } else
                return GP5_PARTY_AREA_KEY_AT(mgr, byte_off);
        }
    }
    return 0;
}
