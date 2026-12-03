// FUN_02066bb8 - readable. matched: src/arm9/FUN_02066bb8.c
/* Update a non-idle thread's priority, re-insert it in priority order, and reschedule. */
#include "psz_nitro_arm_v5.h"

s32 OS_SetThreadPriority(OSThread *thread, s32 priority)
{
    OSThread *iter = g_OsThreadSys.list;
    OSThread *prev_iter = 0;
    OSIntrMode prev_irq = OS_DisableInterrupts();
    while (iter && iter != thread) {
        prev_iter = iter;
        iter = iter->next;
    }
    if (!iter || iter == &g_OsIdleThread) {
        OS_RestoreInterrupts(prev_irq);
        return 0;
    }
    if (iter->priority != priority) {
        if (!prev_iter)
            g_OsThreadSys.list = thread->next;
        else
            prev_iter->next = thread->next;
        thread->priority = priority;
        OSi_InsertThreadToList(thread);
        OS_RescheduleThread();
    }
    OS_RestoreInterrupts(prev_irq);
    return 1;
}
