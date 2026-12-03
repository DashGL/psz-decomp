// FUN_020e9cf8 - readable. matched: src/arm9/FUN_020e9cf8.c
/* Deliver an incoming unreliable GT2 packet to the user callback and update timeout. */
#include "psz_upper_v6.h"

void DwcTransport_OnGt2Unreliable(s32 gt2_conn, void *payload, s32 byte_len)
{
    s32 peer_aid = Upper6_DwcConn_GetAidFromConn(gt2_conn);
    DwcTransportCtrl *ctrl = g_DwcTransportCtrlAlt;
    DwcTransportConn *slot = &ctrl->connections[peer_aid];
    if (slot->recv_buf && slot->recv_buf_size >= byte_len) {
        void (*recv_cb)(s32, void *, s32) = ctrl->recv_cb;
        if (recv_cb)
            recv_cb(peer_aid, payload, byte_len);
        if (g_DwcTransportCtrlAlt->timeout_cb && slot->recv_timeout_ms)
            slot->recv_timeout_tick = Upper6_OsGetTick(slot->recv_timeout_ms);
    }
}
