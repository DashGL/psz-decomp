// FUN_020e9c0c - readable. matched: src/arm9/FUN_020e9c0c.c
/* Send a packet over GT2, queueing reliable payloads on congestion. */
#include "psz_upper_v6.h"

void DwcTransport_SendGt2Raw(s32 aid, const void *payload, s32 size, s32 reliable)
{
    s32 gt2_conn = DwcConn_GetByAid(aid);
    if (reliable) {
        if (Upper6_DwcTransport_IsQueueEmpty()) {
            if (Upper6_Gt2_Send(gt2_conn, payload, size, reliable) == 0)
                return;
        }
        if (DwcTransport_EnqueueSend(gt2_conn, payload, size) == 0)
            Upper6_DwcError_Set(DWC_ERROR_NETWORK, DWC_ECODE_TRANS_ENQUEUE_ERR);
    } else
        Upper6_Gt2_Send(gt2_conn, payload, size, reliable);
}
