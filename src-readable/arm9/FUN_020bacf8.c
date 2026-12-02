// FUN_020bacf8 - readable. matched: src/arm9/FUN_020bacf8.c
/* Poll the WM transport link and drain host or client receive queues according to session state. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void WmTransport_Update(WmTransportCpp *wm)
{
    if (wm->state == WM_STATE_ERROR) {
        wm->Disconnect();
        return;
    }
    WmTransport_PollLink(wm);
    switch (wm->state) {
    case WM_STATE_HOST: {
        s32 peer_idx;

        WmTransport_CheckActive(wm);
        for (peer_idx = 0; peer_idx < WM_PEER_QUEUE_COUNT; peer_idx++) {
            if (wm->peer_states[peer_idx] == 1)
                WmTransport_DrainPeerQueue(wm, wm->peer_queues[peer_idx]);
        }
        break;
    }
    case WM_STATE_CLIENT:
        WmTransport_CheckActive(wm);
        WmTransport_DrainClientQueue(wm);
        break;
    }
}

#ifdef __cplusplus
}
#endif
