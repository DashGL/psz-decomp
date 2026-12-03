// FUN_020e9a38 - readable. matched: src/arm9/FUN_020e9a38.c
/* Invoke the DWC transport receive-timeout callback with the peer's AID if set. */
#include "psz_upper_v4.h"

void DwcTransport_NotifyRecvTimeout(void *conn, s32 user_param)
{
    if (g_DwcTransportCtrlAlt->recv_timeout_cb) {
        s32 peer_aid = DwcConn_GetAidFromConn(conn);
        g_DwcTransportCtrlAlt->recv_timeout_cb(user_param, peer_aid);
    }
}
