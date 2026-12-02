// FUN_020bd2fc - readable. matched: src/arm9/FUN_020bd2fc.c
/* Free a peer allocation through the active WifiSession's peer heap when both are initialized. */
#include <psz_engine_ext.h>

void WifiSession_FreePeerAlloc(void *unused_ctx, void *block)
{
    WifiSessionExt *session = g_WifiSessionExt_G.session;

    if (session) {
        void *peer_heap = session->peer_heap;

        if (peer_heap)
            WifiPeerHeap_Free(peer_heap, block);
    }
}
