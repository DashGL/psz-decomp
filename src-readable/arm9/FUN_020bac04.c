// FUN_020bac04 - readable. matched: src/arm9/FUN_020bac04.c
/* Tear down a local wireless session, destroying peer queues, buffers, and base state. */
#include <psz_engine_v4.h>

WirelessSession *WirelessSession_Dtor(WirelessSession *session)
{
    s32 peer_idx;

    session->vtbl = ENG4_VTBL_PTR(g_WirelessSessionVtbl);
    WmTransport_Shutdown();
    for (peer_idx = 0; peer_idx < WM_PEER_QUEUE_COUNT; peer_idx++) {
        if (session->peer_queues[peer_idx])
            session->peer_queues[peer_idx]->vtbl->destroy(session->peer_queues[peer_idx]);
        session->peer_queues[peer_idx] = 0;
    }
    psz_delete_array(session->work_buf);
    g_WirelessSessionPtr = 0;
    RingBuf_Dtor(&session->tx_ring);
    NetSessionBase_Dtor(session);
    return session;
}
