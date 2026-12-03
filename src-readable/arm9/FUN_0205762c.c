// FUN_0205762c - readable. matched: src/arm9/FUN_0205762c.c
/* Create and start the background CTRDG worker thread if not already initialized. */
#include "psz_nitro_arm_v5.h"

void CTRDGi_InitTaskThread(CTRDGTaskWork *work)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    if (!g_CtrdgTaskWorkPtr) {
        g_CtrdgTaskWorkPtr = work;
        CTRDGi_InitTaskInfo(work->end_task);
        CTRDGi_InitTaskInfo(&g_CtrdgEndTaskInfo);
        work->current_task = 0;
        OS_CreateThread(work, N5_FN_PTR(CTRDGi_TaskThread), work,
                        g_CtrdgTaskStackTop, CTRDG_TASK_STACK_BYTES, CTRDG_TASK_THREAD_PRIO);
        OS_WakeupThreadDirect(work);
    }
    OS_RestoreInterrupts(prev_irq);
}
