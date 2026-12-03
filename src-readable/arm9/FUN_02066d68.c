// FUN_02066d68 - readable. matched: src/arm9/FUN_02066d68.c
/* Increment the scheduler disable nesting counter and return its previous value. */
#include <psz_nitro_arm_v2.h>

u32 OS_DisableScheduler(void)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    u32 prev_count;

    if (g_OSThreadInfoRef.scheduler_lock < OS_SCHEDULER_LOCK_MAX) {
        prev_count = g_OSThreadInfoRef.scheduler_lock;
        g_OSThreadInfoRef.scheduler_lock = prev_count + 1u;
    }
    OS_RestoreInterrupts(prev_irq);
    return prev_count;
}
