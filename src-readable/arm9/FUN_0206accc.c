// FUN_0206accc - readable. matched: src/arm9/FUN_0206accc.c
/* Send an asynchronous single-touch sampling command over PXI channel 6 and update status flags. */
#include "psz_nitro_arm_v5.h"

static inline s32 TPi_SendSamplingPxi(void)
{
    return PXI_SendWordByFifo(TP_PXI_TAG, TP_PXI_CMD_SAMPLING, 0) >= 0;
}

void TP_RequestSamplingAsync(void)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    if (!TPi_SendSamplingPxi()) {
        OS_RestoreInterrupts(prev_irq);
        g_TpWork.err_flg |= TP_FLAG_SAMPLING;
        if (g_TpWork.callback)
            g_TpWork.callback(TP_REQUEST_COMMAND_SAMPLING, TP_RESULT_PXI_BUSY, 0);
    } else {
        g_TpWork.busy_flg |= TP_FLAG_SAMPLING;
        g_TpWork.err_flg &= ~TP_FLAG_SAMPLING;
        OS_RestoreInterrupts(prev_irq);
    }
}
