// FUN_0206b2ac - readable. matched: src/arm9/FUN_0206b2ac.c
/* Atomically acquire the PM PXI command lock with interrupts disabled, returning 1 on success. */
#include "psz_nitro_arm_v4.h"

u32 PMi_TryLock(void)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    if (g_PmWork.lock) {
        OS_RestoreInterrupts(prev_irq);
        return 0;
    }
    g_PmWork.lock = 1;
    OS_RestoreInterrupts(prev_irq);
    return 1;
}
