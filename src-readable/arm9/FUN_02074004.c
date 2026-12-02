// FUN_02074004 - readable. matched: src/arm9/FUN_02074004.c
/* Return the local peer slot index (0 in solo state 6, or -1 if no peer table is bound). */
#include <psz_action_ui.h>

int WifiSession_GetLocalPeerSlot(WifiSession *session)
{
    if (session->session_state == NET_WIFI_STATE_SOLO)
        return 0;
    {
        PeerSlotTable *peers = session->peer_table;

        if (peers)
            return peers->local_peer_slot;
    }
    return -1;
}
