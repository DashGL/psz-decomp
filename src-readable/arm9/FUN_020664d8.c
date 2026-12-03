// FUN_020664d8 - readable. matched: src/arm9/FUN_020664d8.c
/* Select the highest-priority runnable OS thread and perform a context switch unless deferred in IRQ mode. */
#include "psz_arm_tail_v1.h"

void OS_RescheduleThread(void)
{
    At1OsThreadGlobal *global_state;
    At1OsThread *current;
    At1OsThread *next;

    if (g_OsThreadSchedState.disable_resched)
        return;
    global_state = &g_OsThreadGlobal;
    if (g_OsThreadSchedState.irq_depth || OS_GetProcMode() == OS_PROCMODE_IRQ) {
        global_state->need_resched = 1;
        return;
    }
    current = *g_OsThreadSchedState.cur_thread_ptr;
    next = OSi_SelectNextThread();
    if (current == next || !next)
        return;
    if (current->state != OS_THREAD_STATE_TERMINATED && OSi_SaveContext(current))
        return;
    if (g_OsThreadSchedState.switch_cb)
        g_OsThreadSchedState.switch_cb(current, next);
    if (global_state->thread_cb)
        global_state->thread_cb(current, next);
    g_OsThreadSchedState.current_thread = next;
    OSi_LoadContext(next);
}
