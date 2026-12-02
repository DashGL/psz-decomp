// FUN_02073aa8 - readable. matched: src/arm9/FUN_02073aa8.c
/* Forward peer query A to the active peer manager when the network session is in peer mode. */
#include <psz_gameplay_v3.h>

int NetSession_QueryPeerA(s32 peer_idx)
{
    NetSessionGlobals *session = &g_NetSession;
    if (session->mode == NET_SESSION_MODE_PEER) {
        void *peer_mgr = session->peer_mgr;
        if (peer_mgr)
            return Gp3_NetPeerQueryA(peer_mgr, peer_idx);
    }
    return 0;
}
