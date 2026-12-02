// FUN_02073834 - readable. matched: src/arm9/FUN_02073834.c
/* Return the local wireless peer table when the network session is in local wireless mode. */
#include <psz_action_ui.h>

PeerSlotTable *NetSession_GetLocalPeerTable(void)
{
    NetSessionGlobal *net_state = g_NetSession;

    if (net_state->mode == NET_MODE_LOCAL_WIRELESS) {
        LocalWirelessSession *session = net_state->local_session;

        if (session)
            return session->peer_table;
    }
    return 0;
}
