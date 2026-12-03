// FUN_02055a08 - readable. matched: src/arm9/FUN_02055a08.c
/* Initialize common CARD driver state, clone ROM header if non-multiboot, start worker thread, and hook PXI. */
#include "psz_arm_tail_v1.h"
#pragma opt_propagation off

void CARDi_InitCommon(void)
{
    At1CardCommonWork *work = &g_CardCommonWork;

    work->lock_owner = -3;
    work->lock_ref = 0;
    work->lock_target = 0;
    work->result_buf = AT1_PTR(g_CardResultBufWords);
    AT1_MI_CpuFillFast(0, work->result_buf, CARD_RESULT_BUF_SIZE);
    AT1_DC_FlushRange(g_CardResultBufWords, CARD_RESULT_BUF_SIZE);
    work->rom_ctrl_normal = -1;
    work->rom_ctrl_backup = -1;
    if (!AT1_IsCloneBoot())
        AT1_MI_CpuCopy8(AT1_ROM_HEADER_SRC_ADDR, AT1_ROM_HEADER_COPY_ADDR, CARD_ROM_HEADER_COPY_SIZE);
    work->task_priority = 4;
    work->lock_queue_tail = 0;
    work->lock_queue_head = 0;
    work->_pad110 = 0;
    work->busy_queue = 0;
    AT1_OS_CREATE_THREAD_FULL(work->task_thread, CARDi_TaskThreadProc, 0, g_CardTaskStack,
                              CARD_THREAD_STACK_SIZE, work->task_priority);
    OS_WakeupThreadDirectSingle(work->task_thread);
    PXI_SetFifoRecvCallback(CARD_PXI_TAG, AT1_FN_PTR(CARDi_OnBackupPxiRecv));
    if (!AT1_IsCloneBoot())
        CARDi_InitRomCache(1);
}
