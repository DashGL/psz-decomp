// FUN_02066ae4 - readable. matched: src/arm9/FUN_02066ae4.c
/* Trigger thread rescheduling atomically with interrupts disabled. */
#include "psz_nitro_arm_v4.h"

void OS_RescheduleThread(void)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    OSi_RescheduleThread();
    OS_RestoreInterrupts(prev_irq);
}
