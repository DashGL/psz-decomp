// FUN_020646a8 - readable. matched: src/arm9/FUN_020646a8.c
/* Multiboot worker thread loop: dequeue queued tasks, adjust thread priority, run task/done callbacks, and exit on sentinel. */
#include "psz_arm_tail_v1.h"

void MBi_TaskThread(char *task_ctx)
{
    for (;;) {
        At1MbTaskNode *task;
        int irq_state = AT1_OS_DisableInterrupts();
        At1MbTaskCallback cb_fn;
        u32 cur_prio;
        u32 next_prio;

        if (!AT1_MB_TASK_HEAD(task_ctx)) {
            do {
                OS_SetThreadPriority(task_ctx, 0);
                OS_SleepThread(0);
            } while (!AT1_MB_TASK_HEAD(task_ctx));
        }
        task = AT1_MB_TASK_HEAD(task_ctx);
        AT1_MB_TASK_HEAD(task_ctx) = AT1_MB_TASK_HEAD(task_ctx)->next;
        OS_SetThreadPriority(task_ctx, task->flags >> 1);
        AT1_OS_RestoreInterrupts(irq_state);
        cb_fn = task->task_fn;
        if (cb_fn)
            cb_fn(task);
        irq_state = AT1_OS_DisableInterrupts();
        cb_fn = task->done_fn;
        cur_prio = OS_GetThreadPriority(task_ctx);
        if (!AT1_MB_TASK_HEAD(task_ctx))
            next_prio = 0;
        else if (cur_prio < (AT1_MB_TASK_HEAD(task_ctx)->flags >> 1))
            next_prio = AT1_MB_TASK_HEAD(task_ctx)->flags >> 1;
        else
            next_prio = cur_prio;
        if (next_prio != cur_prio)
            OS_SetThreadPriority(task_ctx, next_prio);
        task->next = 0;
        task->flags &= ~1u;
        if (cb_fn)
            cb_fn(task);
        if (AT1_CHAR_PTR(task) == AT1_MB_TASK_END_SENTINEL(task_ctx))
            break;
        AT1_OS_RestoreInterrupts(irq_state);
    }
    OS_ExitThread();
}
