// FUN_02085504 - readable. matched: src/arm9/FUN_02085504.c
/* Find the last party peer ID (excluding excluded_peer) whose actor metric is within [0, 102400). */
#include <psz_gameplay_v5.h>

s32 PartyMgr_FindLastEligiblePeer(s32 excluded_peer)
{
    s32 matched_peer = -1;
    s32 slot_idx;

    if (g_PartyMgrUnk) {
        for (slot_idx = 0; slot_idx < PARTY_MAX_SLOTS; slot_idx++) {
            s32 byte_off = PARTY_SLOT_STRIDE * slot_idx;
            s32 peer_id = GP5_PARTY_SLOT_AT(g_PartyMgrUnk, byte_off)->peer_id;

            if (excluded_peer != peer_id) {
                PartyPeerActorInfo *info = PartyMgr_GetPeerActorInfo(peer_id);

                if (info) {
                    s32 stat_val = info->peer_stat;

                    if (stat_val >= 0 && stat_val < PARTY_PEER_STAT_LIMIT)
                        matched_peer = GP5_PARTY_SLOT_AT(g_PartyMgrUnk, byte_off)->peer_id;
                }
            }
        }
    }
    return matched_peer;
}
