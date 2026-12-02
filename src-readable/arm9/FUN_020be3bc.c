// FUN_020be3bc - readable. matched: src/arm9/FUN_020be3bc.c
/* Hard-close and clear the peer slot named by the event descriptor when valid and active. */
#include <psz_engine_ext.h>

void WifiSession_DisconnectPeer(WifiSessionExt *session, const WifiPeerEventDesc *ev_desc)
{
    u32 peer_slot = ev_desc->peer_slot;

    if (peer_slot < WIFI_PEER_SLOT_COUNT && session->peer_active[peer_slot]) {
        DWC_CloseConnectionHard(peer_slot);
        WifiSession_ClearPeerSlot(session, peer_slot);
    }
}
