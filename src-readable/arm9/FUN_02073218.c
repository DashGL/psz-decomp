// FUN_02073218 - readable. matched: src/arm9/FUN_02073218.c
/* Check whether the specified party slot index is connected in the active session mode. */
#include <psz_action_ui.h>

int NetSession_IsPartySlotActive(int slot_idx)
{
    PeerSlotTable *peers;

    switch (g_NetSession[0].mode) {
    case NET_MODE_SOLO:
        return slot_idx == 0;
    case NET_MODE_LOCAL_WIRELESS:
        peers = NetSession_GetLocalPeerTable();
        if (peers)
            return peers->slot_connected[slot_idx] == NET_PEER_SLOT_CONNECTED;
        break;
    case NET_MODE_WIFI:
        peers = NetSession_GetWifiPeerTable();
        if (peers)
            return peers->slot_connected[slot_idx] == NET_PEER_SLOT_CONNECTED;
        break;
    }
    return 0;
}
