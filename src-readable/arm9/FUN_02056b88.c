// FUN_02056b88 - readable. matched: src/arm9/FUN_02056b88.c
/* Send a CARD PXI command to ARM7 with cache flush/invalidate and retry on timeout, returning 1 on success. */
#include "psz_arm_tail_v1.h"

int CARDi_RequestPxi(At1CardCommonWork *work, int cmd, int retry_max)
{
    int result;

    if (!(AT1_VOL_U32(work->flags) & CARD_STAT_INIT_PXI)) {
        AT1_VOL_U32(work->flags) |= CARD_STAT_INIT_PXI;
        while (!PXI_IsCallbackReady(CARD_PXI_TAG, 1))
            AT1_OS_SpinWait(100);
        CARDi_RequestPxi(work, 0, 1);
    }
    AT1_DC_FlushRange(work->result_buf, CARD_RESULT_BUF_SIZE);
    DC_WaitWriteBufferEmpty();
    do {
        work->pxi_cmd = cmd;
        AT1_VOL_U32(work->flags) |= CARD_STAT_REQ_PENDING;
        while (PXI_SendWordByFifo(CARD_PXI_TAG, cmd, 1) < 0) {}
        if (!cmd) {
            At1CardResultBuf *res_buf = work->result_buf;
            while (PXI_SendWordByFifo(CARD_PXI_TAG, AT1_INT(res_buf), 1) < 0) {}
        }
        {
            int irq_state = AT1_OS_DisableInterrupts();
            while (AT1_VOL_U32(work->flags) & CARD_STAT_REQ_PENDING)
                OS_SleepThread(0);
            AT1_OS_RestoreInterrupts(irq_state);
        }
        DC_InvalidateRange(work->result_buf, CARD_RESULT_BUF_SIZE);
        result = work->result_buf->result;
    } while (result == CARD_RESULT_TIMEOUT && --retry_max > 0);
    return result == CARD_RESULT_SUCCESS;
}
