// FUN_02073fb0 - readable. matched: src/arm9/FUN_02073fb0.c
/* Count connected peers in a Wi-Fi session, returning 1 directly when in solo state 6. */
#include <psz_action_ui.h>

int WifiSession_CountActivePeers(WifiSession *session)
{
    int active_count;
    int slot_idx;
    PeerSlotTable *peers;

    if (session->session_state == NET_WIFI_STATE_SOLO)
        return 1;
    active_count = 0;
    peers = session->peer_table;
    for (slot_idx = 0; slot_idx < NET_PARTY_MAX_SLOTS; slot_idx++)
        if (peers->slot_connected[slot_idx] == NET_PEER_SLOT_CONNECTED)
            active_count++;
    return active_count;
}
