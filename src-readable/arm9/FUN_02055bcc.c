// FUN_02055bcc - readable. matched: src/arm9/FUN_02055bcc.c
/* Update the CARD worker thread priority with interrupts disabled and return the previous priority. */
#include "psz_nitro_arm_v4.h"

u32 CARD_SetThreadPriority(u32 priority)
{
    CardCommonWork *work = CARD_COMMON_WORK_PTR();
    OSIntrMode prev_irq = OS_DisableInterrupts();
    u32 prev_priority = work->task_priority;
    work->task_priority = priority;
    OS_SetThreadPriority(work->task_thread, priority);
    OS_RestoreInterrupts(prev_irq);
    return prev_priority;
}
