// FUN_02085750 - readable. matched: src/arm9/FUN_02085750.c
/* Count non-paused party slots matching area_desc or flagged in redirected state 3. */
#include <psz_gameplay_v5.h>

s32 PartyMgr_CountPeersInArea(void *area_desc)
{
    s32 peer_count = 0;
    s32 slot_idx;
    PartyManagerHeader *mgr = g_PartyMgr;

    if (mgr) {
        for (slot_idx = 0; slot_idx < PARTY_MAX_SLOTS; slot_idx++) {
            s32 byte_off = PARTY_SLOT_STRIDE * slot_idx;

            if (FieldArea_KeysEqual(GP5_PARTY_AREA_KEY_AT(mgr, byte_off), area_desc) ||
                (mgr = g_PartyMgr, GP5_PARTY_SLOT_AT(mgr, byte_off)->role_state == PARTY_PEER_STATE_REDIRECT)) {
                mgr = g_PartyMgr;
                if (GP5_PARTY_SLOT_AT(mgr, byte_off)->paused != 1)
                    peer_count++;
            }
        }
    }
    return peer_count;
}
