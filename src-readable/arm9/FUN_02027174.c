// FUN_02027174 - readable. matched: src/arm9/FUN_02027174.c
/* Wait for at least min_len bytes in the send pipe ring buffer and report space and offset. */
#include "psz_nns_arm_v4.h"

s32 SOCLi_WaitSendBufferSpace(SoclSocket4 *sock, s32 req_len, s32 min_len, s32 *out_write_pos, s32 block_flag)
{
    SoclSendPipe4 *send_pipe = sock->send_pipe;
    OSIntrMode irq_state;
    s32 avail_bytes;

    if (min_len > req_len)
        min_len = req_len;
    irq_state = OS_DisableInterrupts();
    while (1) {
        avail_bytes = SOCLi_GetSendBufferFreeSpace4(sock);
        if (avail_bytes >= min_len) {
            u16 *write_pos_ptr = &send_pipe->wrt_write_pos;
            u16 cur_pos = *write_pos_ptr;

            if (avail_bytes >= req_len)
                avail_bytes = req_len;
            *out_write_pos = cur_pos;
            break;
        }
        if (!(block_flag & SOCL_BLOCK_FLAG_WAIT)) {
            avail_bytes = 0;
            break;
        }
        OS_SleepThread4(send_pipe->wait_queue);
    }
    OS_RestoreInterrupts(irq_state);
    return avail_bytes;
}
