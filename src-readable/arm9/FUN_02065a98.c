// FUN_02065a98 - readable. matched: src/arm9/FUN_02065a98.c
/* Sleep the current thread until any requested hardware interrupt flag becomes set in DTCM. */
#include <psz_nitro_arm_v2.h>

void OS_WaitIrq(s32 clear, u32 irq_flags)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();

    if (clear)
        OS_DTCM_IRQ_CHECK() &= ~irq_flags;

    OS_RestoreInterrupts(prev_irq);
    if (irq_flags & OS_DTCM_IRQ_CHECK())
        return;

    do
        OS_SleepThread(&g_OSIrqThreadQueue);
    while (!(irq_flags & OS_DTCM_IRQ_CHECK()));
}
