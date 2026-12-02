// FUN_02073acc - readable. matched: src/arm9/FUN_02073acc.c
/* Forward peer query B to the active peer manager when the network session is in peer mode. */
#include <psz_gameplay_v3.h>

int NetSession_QueryPeerB(s32 peer_idx)
{
    NetSessionGlobals *session = &g_NetSession;
    if (session->mode == NET_SESSION_MODE_PEER) {
        void *peer_mgr = session->peer_mgr;
        if (peer_mgr)
            return Gp3_NetPeerQueryB(peer_mgr, peer_idx);
    }
    return 0;
}
