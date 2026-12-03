// FUN_02066d9c - readable. matched: src/arm9/FUN_02066d9c.c
/* Decrement the scheduler disable nesting counter if nonzero and return its previous value. */
#include <psz_nitro_arm_v2.h>

u32 OS_EnableScheduler(void)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    u32 prev_count = 0;
    u32 cur_lock = g_OSThreadInfo.scheduler_lock;

    if (cur_lock) {
        prev_count = cur_lock;
        g_OSThreadInfo.scheduler_lock = cur_lock - 1u;
    }
    OS_RestoreInterrupts(prev_irq);
    return prev_count;
}
