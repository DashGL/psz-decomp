// FUN_020243ec - readable. matched: src/arm9/FUN_020243ec.c
/* Consume read bytes from a CPS socket receive buffer and emit a TCP window-update ACK. */
#include "psz_nns_arm_v4.h"

void CPSi_TcpConsume(u32 byte_count, CpsSoc4 *soc)
{
    OSIntrMode irq_state = OS_DisableInterrupts();
    u32 cur_len = soc->rcvbuf_len;
    s32 was_full = 0;

    if (cur_len == soc->rcvbuf_size && byte_count)
        was_full = 1;
    if (byte_count >= cur_len)
        soc->rcvbuf_len = 0;
    else {
        u8 *buf_base = soc->rcvbuf_data;

        cur_len -= byte_count;
        soc->rcvbuf_len = cur_len;
        MSL_MemMove4(buf_base, buf_base + byte_count, cur_len);
    }
    OS_RestoreInterrupts(irq_state);
    if (soc->state != CPS_UDP_STATE_OPEN_V4 && soc->state != CPS_UDP_STATE_PING_V4) {
        if (!soc->rcvbuf_len || was_full)
            CPSi_SendTcpAck4(soc, CPS_TCP_ACK_REASON_CONSUME);
    }
}
