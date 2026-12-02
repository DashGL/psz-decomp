// FUN_020bdd0c - readable. matched: src/arm9/FUN_020bdd0c.c
/* Clear a disconnected peer slot, release its queue, and elect a new active host slot if needed. */
#include <psz_engine_ext.h>

void WifiSession_ClearPeerSlot(WifiSessionExt *session, s32 peer_slot)
{
    session->peer_active[peer_slot] = 0;
    WifiSession_ReleasePeerSlot(session, peer_slot);
    session->peer_state[peer_slot] = 0;
    if (session->host_slot == peer_slot) {
        s8 candidate = 0;

        for (; candidate < WIFI_PEER_SLOT_COUNT; candidate = EXT_TO_S8(candidate + 1)) {
            if (session->peer_active[candidate] == 1) {
                session->host_slot = candidate;
                break;
            }
        }
        if (session->host_slot == peer_slot)
            session->host_slot = 0;
    }
}
