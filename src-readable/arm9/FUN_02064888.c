// FUN_02064888 - readable. matched: src/arm9/FUN_02064888.c
/* Enqueue a prioritized task onto the multiboot worker thread's sorted task list under IRQ lock. */
#include "psz_arm_tail_v1.h"

void MBi_SetTask(At1MbTaskItem *task, int task_fn, int done_fn, u32 prio)
{
    At1MbTaskCtx *ctx = g_MbTaskCtxPtr;
    int irq_state;

    if (!MBi_IsTaskAvailable())
        return;
    if (task->active)
        return;
    if (prio > 0x1f) {
        u32 cur_prio = OS_GetThreadPriority(ctx);
        if (prio == 0x20)
            prio = cur_prio ? (cur_prio - 1) : 0;
        else if (prio == 0x21)
            prio = (cur_prio < 0x1f) ? (cur_prio + 1) : 0x1f;
        else if (prio == 0x22)
            prio = cur_prio;
        else
            prio = 0x1f;
    }
    irq_state = AT1_OS_DisableInterrupts();
    task->active = 1;
    task->prio = prio;
    task->task_fn = task_fn;
    task->done_fn = done_fn;
    if (!ctx->head) {
        if (task == &ctx->end_sentinel)
            g_MbTaskCtxPtr = 0;
        ctx->head = task;
        OS_WakeupThreadDirectSingle(ctx);
    } else {
        At1MbTaskItem *cursor = ctx->head;
        if (task == &ctx->end_sentinel) {
            At1MbTaskItem *next_item = cursor->next;
            while (next_item) {
                cursor = next_item;
                next_item = cursor->next;
            }
            cursor->next = task;
            g_MbTaskCtxPtr = 0;
        } else if (prio < cursor->prio) {
            ctx->head = task;
            task->next = cursor;
        } else {
            At1MbTaskItem *next_item;
            while ((next_item = cursor->next) && prio >= next_item->prio)
                cursor = next_item;
            task->next = next_item;
            cursor->next = task;
        }
    }
    AT1_OS_RestoreInterrupts(irq_state);
}
