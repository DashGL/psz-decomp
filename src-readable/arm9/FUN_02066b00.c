// FUN_02066b00 - readable. matched: src/arm9/FUN_02066b00.c
/* Move the current thread behind all equal-priority peers in the thread list and reschedule. */
#include "psz_nitro_arm_v5.h"

static inline OSThread *OSi_GetCurrentThread(void)
{
    return g_OsThreadSys.current;
}

void OS_YieldThread(void)
{
    OSThread *cur_thread = OSi_GetCurrentThread();
    OSThread *iter;
    OSThread *before_cur = 0;
    OSThread *last_same = 0;
    s32 same_count = 0;
    OSIntrMode prev_irq = OS_DisableInterrupts();
    OSThread *prev_iter = 0;
    iter = g_OsThreadSys.list;
    while (iter) {
        if (iter == cur_thread)
            before_cur = prev_iter;
        if (cur_thread->priority == iter->priority) {
            last_same = iter;
            same_count++;
        }
        prev_iter = iter;
        iter = iter->next;
    }
    if (same_count <= 1 || last_same == cur_thread) {
        OS_RestoreInterrupts(prev_irq);
        return;
    }
    if (!before_cur)
        g_OsThreadSys.list = cur_thread->next;
    else
        before_cur->next = cur_thread->next;
    cur_thread->next = last_same->next;
    last_same->next = cur_thread;
    OS_RescheduleThread();
    OS_RestoreInterrupts(prev_irq);
}
