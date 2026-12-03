// FUN_020e9dc8 - readable. matched: src/arm9/FUN_020e9dc8.c
/* Append an incoming reliable body chunk and invoke the user receive callback when full. */
#include "psz_upper_v6.h"

void DwcTransport_HandleBodyPacket(s32 peer_aid, const void *chunk_data, s32 chunk_len)
{
    DwcTransportConn *slot = &g_DwcTransportCtrl->connections[peer_aid];
    if (Upper6_DwcTransport_GetRecvSt(peer_aid) == DWC_TRANSPORT_RECV_BODY) {
        if (slot->recv_cur + chunk_len > slot->recv_buf_size) {
            Upper6_DwcError_Set(DWC_ERROR_NETWORK, DWC_ECODE_TRANS_OVERFLOW_ERR);
            return;
        }
        MI_CpuCopy8(chunk_data, slot->recv_buf + slot->recv_cur, chunk_len);
    }
    slot->recv_cur += chunk_len;
    if (slot->recv_cur == slot->recv_total) {
        s32 total_bytes = slot->recv_total;
        slot->recv_state = DWC_TRANSPORT_RECV_READY;
        slot->recv_cur = 0;
        slot->recv_total = 0;
        if (g_DwcTransportCtrl->recv_cb)
            g_DwcTransportCtrl->recv_cb(peer_aid, slot->recv_buf, total_bytes);
    }
    if (g_DwcTransportCtrl->timeout_cb && slot->recv_timeout_ms)
        slot->recv_timeout_tick = Upper6_OsGetTick();
}
