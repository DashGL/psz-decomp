// FUN_020bac54 - readable. matched: src/arm9/FUN_020bac54.c
/* Shut down the WM wireless transport, destroy its peer queues and work buffer, and delete self. */
#include <psz_engine_v5.h>

WmTransport *WmTransport_Delete(WmTransport *wm)
{
    s32 peer_idx;

    wm->vtbl = ENG5_VTBL_ADDR(g_WmTransportVtblDel);
    WmDriver_Shutdown();
    for (peer_idx = 0; peer_idx < WM_PEER_QUEUE_COUNT; peer_idx++) {
        ENG5_SAFE_DESTROY_V1(wm->peer_rings[peer_idx]);
        wm->peer_rings[peer_idx] = 0;
    }
    psz_delete_array(wm->work_buf);
    g_WmTransportInstanceDel = 0;
    RingBuf_Dtor(&wm->send_ring);
    NetBase_Dtor(wm);
    psz_delete(wm);
    return wm;
}
