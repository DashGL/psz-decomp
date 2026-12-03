// FUN_02066a94 - readable. matched: src/arm9/FUN_02066a94.c
/* Mark a sleeping thread ready and reschedule immediately with interrupts disabled. */
#include "psz_nitro_arm_v4.h"

void OS_WakeupThreadDirect(OSThread *thread)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    thread->state = OS_THREAD_STATE_READY;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(prev_irq);
}
