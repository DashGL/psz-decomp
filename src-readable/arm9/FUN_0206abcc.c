// FUN_0206abcc - readable. matched: src/arm9/FUN_0206abcc.c
/* Configure and request asynchronous touch-panel auto-sampling over the ARM7 PXI channel. */
#include "psz_arm_tail_v1.h"

void TP_RequestSamplingAsync(int vcount, u16 freq, At1TpSample *buf, u32 length)
{
    u32 idx;
    int irq_state;

    AT1_TP_VOL_RING_BUF(g_TpWork) = buf;
    g_TpWork.latest_index = 0;
    g_TpWork.sampling_freq = freq;
    g_TpWork.ring_length = length;
    for (idx = 0; idx < length; idx++)
        AT1_TP_VOL_RING_BUF(g_TpWork)[idx].touch = 0;
    irq_state = AT1_OS_DisableInterrupts();
    if (!(At1_TpSendTwoWords((freq & 0xff) | TP_CMD_AUTO_SAMPLING, vcount | TP_CMD_SAMPLING_CFG) & 0xff)) {
        void (*cb)(int, int, int);
        AT1_OS_RestoreInterrupts(irq_state);
        g_TpWork.error_flags |= TP_FLAG_SAMPLING_BUSY;
        cb = g_TpWork.callback;
        if (cb)
            cb(1, TP_CB_RESULT_SEND_FAIL, 0);
    } else {
        g_TpWork.busy_flags |= TP_FLAG_SAMPLING_BUSY;
        g_TpWork.error_flags &= ~TP_FLAG_SAMPLING_BUSY;
        AT1_OS_RestoreInterrupts(irq_state);
    }
}
