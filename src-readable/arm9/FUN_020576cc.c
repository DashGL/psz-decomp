// FUN_020576cc - readable. matched: src/arm9/FUN_020576cc.c
/* Worker thread loop that sleeps for queued CTRDG tasks, executes them, and runs callbacks. */
#include "psz_nitro_arm_v5.h"

void CTRDGi_TaskThread(CTRDGTaskWork *work)
{
    CTRDGTaskInfo task_copy;
    do {
        OSIntrMode prev_irq;
        MI_CpuFill8(&task_copy, 0, sizeof(task_copy));
        prev_irq = OS_DisableInterrupts();
        while (!work->current_task)
            OS_SleepThread(0);
        task_copy = *work->current_task;
        OS_RestoreInterrupts(prev_irq);
        if (task_copy.task_func)
            task_copy.result = task_copy.task_func(&task_copy);
        prev_irq = OS_DisableInterrupts();
        N5_CTRDG_TASK_BUSY = 0;
        if (task_copy.callback)
            task_copy.callback(&task_copy);
        if (!g_CtrdgTaskWorkPtr)
            break;
        work->current_task = 0;
        OS_RestoreInterrupts(prev_irq);
    } while (1);
    OS_ExitThread();
}
