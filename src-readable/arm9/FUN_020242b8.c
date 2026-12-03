// FUN_020242b8 - readable. matched: src/arm9/FUN_020242b8.c
/* Sleep under IRQ lock until a UDP packet arrives on soc, then return its buffer and length. */
#include "psz_nns_arm_v3.h"

u8 *CPSi_UdpReadWait(s32 *out_len, CpsSoc *soc)
{
    s32 avail_len;
    OSIntrMode irq = OS_DisableInterrupts();

    while (!(avail_len = soc->rcvbuf_len)) {
        soc->block_type = CPS_BLOCK_UDP_READ;
        OS_SleepThread(0);
    }
    OS_RestoreInterrupts(irq);
    *out_len = avail_len;
    return soc->rcvbuf_data;
}
