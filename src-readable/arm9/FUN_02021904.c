// FUN_02021904 - readable. matched: src/arm9/FUN_02021904.c
/* Sleep until the CPS RX ring has a frame, skip wrap markers, and return frame pointer and size. */
#include "psz_nns_arm_v4.h"

u8 *CPSi_PeekRxRingFrame(s32 *out_len)
{
    OSIntrMode irq_state = OS_DisableInterrupts();
    u16 entry_len;
    u8 *ring_base;

    while (g_CpsState4.rx_read_pos == g_CpsState4.rx_write_pos) {
        g_CpsState4.rx_wait_thread = g_OsThreadInfo4.current;
        OS_SleepThread4(0);
        g_CpsState4.rx_wait_thread = 0;
    }
    OS_RestoreInterrupts(irq_state);
    ring_base = g_CpsState4.rx_buf_base;
    do {
        if (NNS4_U32(g_CpsState4.rx_buf_size - g_CpsState4.rx_read_pos) < CPS_RX_RING_LEN_FIELD_BYTES)
            g_CpsState4.rx_read_pos = 0;
        entry_len = NNS4_CPS_RX_RING_LEN_AT(ring_base, g_CpsState4.rx_read_pos);
        if (!entry_len)
            g_CpsState4.rx_read_pos = 0;
    } while (!entry_len);
    *out_len = entry_len - CPS_RX_RING_LEN_FIELD_BYTES;
    return g_CpsState4.rx_buf_base + g_CpsState4.rx_read_pos + CPS_RX_RING_LEN_FIELD_BYTES;
}
