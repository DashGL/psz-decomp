// FUN_020e993c - readable. matched: src/arm9/FUN_020e993c.c
/* Configure the receive buffer for a peer AID unless a receive is currently busy. */
#include "psz_upper_v4.h"

u32 DwcTransport_SetRecvBuffer(u32 aid, void *recv_buf, u32 recv_buf_size)
{
    DwcTransportConn *slot = DwcTransport_GetConnSlot(aid);
    if (DwcTransport_GetRecvState(aid) == DWC_TRANSPORT_RECV_BUSY)
        return 0;
    slot->recv_buf = recv_buf;
    slot->recv_buf_size = recv_buf_size;
    slot->recv_state = DWC_TRANSPORT_RECV_READY;
    slot->recv_size = 0;
    slot->recv_written = 0;
    return 1;
}
