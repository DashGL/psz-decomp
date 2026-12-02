// FUN_020bab7c - readable. matched: src/arm9/FUN_020bab7c.c
/* Construct the WM local wireless transport, allocate peer ring buffers, and start the driver. */
#include <psz_engine_v5.h>

WmTransport *WmTransport_Ctor(WmTransport *wm, s32 channel, s32 send_heap, s32 recv_heap)
{
    s32 peer_idx;

    NetBase_Ctor(wm);
    wm->vtbl = ENG5_VTBL_ADDR(g_WmTransportVtbl);
    RingBuf_Ctor(&wm->send_ring, send_heap, WM_SEND_RINGBUF_SIZE);
    wm->state = 0;
    wm->work_buf = 0;
    wm->flags_54 = 0;
    wm->field_58 = 0;
    g_WmTransportInstance = wm;
    for (peer_idx = 0; peer_idx < WM_PEER_QUEUE_COUNT; peer_idx++) {
        Eng5VtblObj *ring_mem = psz_new(WM_PEER_RINGBUF_ALLOC_SIZE);

        if (ring_mem)
            ring_mem = RingBuf_Ctor(ring_mem, recv_heap, WM_SEND_RINGBUF_SIZE);
        wm->peer_rings[peer_idx] = ring_mem;
    }
    wm->work_buf = psz_new_aligned(WM_WORK_BUF_SIZE, WM_WORK_BUF_ALIGN);
    WmTransport_ResetPeers(wm);
    WmDriver_Init(channel, 0, 0, 1);
    WmDriver_SetRecvCallback(WmTransport_OnRecvCallback);
    return wm;
}
