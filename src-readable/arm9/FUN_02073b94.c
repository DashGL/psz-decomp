// FUN_02073b94 - readable. matched: src/arm9/FUN_02073b94.c
/* Forward a two-parameter peer query to the active peer manager when in peer mode. */
#include <psz_gameplay_v3.h>

int NetSession_QueryPeerPair(s32 param_a, s32 param_b)
{
    NetSessionGlobals *session = &g_NetSession;
    if (session->mode == NET_SESSION_MODE_PEER) {
        void *peer_mgr = session->peer_mgr;
        if (peer_mgr)
            return Gp3_NetPeerQueryPair(peer_mgr, param_a, param_b);
    }
    return 0;
}
