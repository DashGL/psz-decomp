// FUN_0206ad64 - readable. matched: src/arm9/FUN_0206ad64.c
/* Send an asynchronous auto-sampling start request over PXI channel 6 and update status flags. */
#include "psz_nitro_arm_v5.h"

static inline s32 TPi_SendAutoStartPxi(s32 freq)
{
    return PXI_SendWordByFifo(TP_PXI_TAG, freq | TP_PXI_CMD_AUTO_START_BASE, 0) >= 0;
}

void TP_RequestAutoSamplingStartAsync(s32 vcount, s32 freq)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    if (!TPi_SendAutoStartPxi(freq)) {
        OS_RestoreInterrupts(prev_irq);
        g_TpWork.err_flg |= TP_FLAG_AUTO_START;
        if (g_TpWork.callback)
            g_TpWork.callback(TP_REQUEST_COMMAND_AUTO_START, TP_RESULT_PXI_BUSY, 0);
        return;
    }
    g_TpWork.busy_flg |= TP_FLAG_AUTO_START;
    g_TpWork.err_flg &= ~TP_FLAG_AUTO_START;
    OS_RestoreInterrupts(prev_irq);
}
