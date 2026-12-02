// FUN_02073850 - readable. matched: src/arm9/FUN_02073850.c
/* Return the Wi-Fi peer table when the network session is in Wi-Fi mode. */
#include <psz_action_ui.h>

PeerSlotTable *NetSession_GetWifiPeerTable(void)
{
    NetSessionGlobal *net_state = g_NetSession;

    if (net_state->mode == NET_MODE_WIFI) {
        WifiSession *session = net_state->wifi_session;

        if (session)
            return session->peer_table;
    }
    return 0;
}
