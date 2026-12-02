// FUN_020bd348 - readable. matched: src/arm9/FUN_020bd348.c
/* Enqueue an outgoing packet into every connected peer's ring buffer, dropping on overflow. */
#include <psz_engine_v4.h>

void DwcSession_BroadcastToQueues(DwcSession *session, void *packet)
{
    s32 aid;

    for (aid = 0; aid < NET_MAX_PEERS; aid++) {
        void *peer_ring = session->peer_queues[aid];

        if (peer_ring && session->peer_connected[aid] == 1 && !RingBuf_PushPacket(peer_ring, packet))
            DwcSession_DropPeer(session, aid);
    }
}
