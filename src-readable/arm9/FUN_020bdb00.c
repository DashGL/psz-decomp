// FUN_020bdb00 - readable. matched: src/arm9/FUN_020bdb00.c
/* Handle DWC match completion callback: allocate send rings and recv buffers for every remote peer. */
#include "psz_upper_v7.h"

void WifiMatch_OnConnected(UpperWifiMatchMgr *mgr, s32 match_err, s32 cancel_flag, u32 unused_param)
{
    u8 peer_idx;
    if (match_err == 0) {
        if (cancel_flag == 0) {
            mgr->state = UPPER_WIFI_STATE_CONNECTED;
            mgr->own_aid = Dwc_GetMyAid();
            mgr->sync_ready = 0;
            WifiMatch_ResetPeerSlots(mgr);
            for (peer_idx = 0; peer_idx < Dwc_GetNumConnected(); peer_idx++) {
                if (peer_idx != mgr->own_aid) {
                    s32 alloc_addr = UPPER7_TO_S32(psz_new(sizeof(UpperRingBuffer)));
                    if (alloc_addr)
                        alloc_addr = RingBuf_Init(alloc_addr, mgr->ring_pool, UPPER_WIFI_SEND_RING_CAP);
                    mgr->peer_send_rings[peer_idx] = alloc_addr;
                    alloc_addr = UPPER7_TO_S32(Upper_AllocBytes(UPPER_WIFI_RECV_BUF_SIZE));
                    mgr->peer_recv_bufs[peer_idx] = alloc_addr;
                    DwcTransport_SetRecvBuf(peer_idx, alloc_addr, UPPER_WIFI_RECV_BUF_SIZE);
                }
                mgr->peer_joined[peer_idx] = 1;
            }
        } else
            mgr->state = UPPER_WIFI_STATE_ERROR;
    } else
        mgr->error_state = 2;
}
