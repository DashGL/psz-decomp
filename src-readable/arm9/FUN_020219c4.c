// FUN_020219c4 - readable. matched: src/arm9/FUN_020219c4.c
/* Advance the CPS RX ring buffer read cursor past the current packet under IRQ lock. */
#include "psz_nns_arm_v3.h"

void CPSi_ConsumeRxRingPacket(void)
{
    OSIntrMode irq = OS_DisableInterrupts();

    g_CpsState.rx_read_pos += NNS3_READ_U16(g_CpsState.rx_buf_base + g_CpsState.rx_read_pos);
    if (g_CpsState.rx_read_pos >= g_CpsState.rx_buf_size)
        g_CpsState.rx_read_pos = 0;
    OS_RestoreInterrupts(irq);
}
