// FUN_0202430c - readable. matched: src/arm9/FUN_0202430c.c
/* Wait for readable TCP data while established, returning the receive buffer pointer and length. */
#include "psz_nns_arm_v3.h"

u8 *CPSi_TcpReadWait(s32 *out_len, CpsSoc *soc)
{
    if (!soc->rcvbuf_len && soc->state == CPS_TCP_STATE_ESTABLISHED) {
        OSIntrMode irq = OS_DisableInterrupts();
        while (!soc->rcvbuf_len && soc->state == CPS_TCP_STATE_ESTABLISHED) {
            soc->block_type = CPS_BLOCK_TCP_READ;
            OS_SleepThread(0);
        }
        OS_RestoreInterrupts(irq);
    } else
        OS_YieldThread();
    *out_len = soc->rcvbuf_len;
    return *out_len ? soc->rcvbuf_data : 0;
}
