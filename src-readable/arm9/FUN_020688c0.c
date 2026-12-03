// FUN_020688c0 - readable. matched: src/arm9/FUN_020688c0.c
/* Pack a 26-bit payload, 5-bit tag, and error bit into a PXI FIFO word and push to ARM7. */
#include "psz_nitro_arm_v5.h"

s32 PXI_SendWordByFifo(s32 fifotag, u32 data, s32 err)
{
    PXIFifoMessage pkt;
    OSIntrMode prev_irq;
    pkt.e.tag = N5_U32(fifotag);
    pkt.e.err = N5_U32(err);
    pkt.e.data = data;
    if (N5_PXI_REGS->cnt & PXI_FIFO_CNT_ERR_FLAG) {
        N5_PXI_REGS->cnt |= PXI_FIFO_CNT_ERR_CLEAR_ENABLE;
        return PXI_FIFO_ERR_ERROR;
    }
    prev_irq = OS_DisableInterrupts();
    if (N5_PXI_REGS->cnt & PXI_FIFO_CNT_SEND_FULL) {
        OS_RestoreInterrupts(prev_irq);
        return PXI_FIFO_ERR_BUSY;
    }
    N5_PXI_REGS->send = pkt.raw;
    OS_RestoreInterrupts(prev_irq);
    return PXI_FIFO_SUCCESS;
}
