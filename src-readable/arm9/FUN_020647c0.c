// FUN_020647c0 - readable. matched: src/arm9/FUN_020647c0.c
/* Initialize and start the Multiboot background task thread using the caller-supplied work buffer. */
#include "psz_nitro_arm_v5.h"

void MBi_InitTaskThread(MBTaskWork *work, u32 work_size)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    if (!g_MbTaskWork) {
        g_MbTaskWork = work;
        MBi_InitTaskInfo(work->end_task);
        work->current_task = 0;
        OS_CreateThread(work, MBi_TaskThread, work,
                        N5_ADDR_ADD(N5_ADDR_ADD(work, MB_TASK_WORK_HDR_BYTES),
                                    N5_ALIGN4_DOWN(work_size - MB_TASK_WORK_HDR_BYTES)),
                        N5_ALIGN4_DOWN(work_size - MB_TASK_WORK_HDR_BYTES), 0);
        OS_WakeupThreadDirect(work);
    }
    OS_RestoreInterrupts(prev_irq);
}
