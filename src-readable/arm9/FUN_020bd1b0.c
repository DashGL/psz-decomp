// FUN_020bd1b0 - readable. matched: src/arm9/FUN_020bd1b0.c
/* Release the receive buffer and delete the peer queue object for a valid WifiSession slot. */
#include <psz_engine.h>

#ifdef __cplusplus
extern "C" {
#endif

void WifiSession_ReleasePeerSlot(WifiSessionCpp *session, s32 slot)
{
    if (slot >= 0 && slot < WIFI_PEER_MAX) {
        if (session->peer_bufs[slot]) {
            psz_delete_buf(session->peer_bufs[slot]);
            session->peer_bufs[slot] = 0;
        }
        if (session->peer_queues[slot]) {
            delete session->peer_queues[slot];
            session->peer_queues[slot] = 0;
        }
    }
}

#ifdef __cplusplus
}
#endif
