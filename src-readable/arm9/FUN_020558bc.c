// FUN_020558bc - readable. matched: src/arm9/FUN_020558bc.c
/* Assign a task handler to the CARD worker thread, mark it pending, and wake the thread. */
#include "psz_nitro_arm_v4.h"

void CARDi_SetTask(u32 task_func)
{
    CardCommonWork *work = CARD_COMMON_WORK_PTR();
    u32 next_flags;
    OS_SetThreadPriority(work->task_thread, work->task_priority);
    next_flags = work->flag | CARD_STAT_TASK;
    work->cur_thread = work->task_thread;
    work->task_func = task_func;
    work->flag = next_flags;
    OS_WakeupThreadDirect(CARD_WORK_THREAD_PTR(work));
}
