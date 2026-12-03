// FUN_020641b0 - readable. matched: src/arm9/FUN_020641b0.c
/* Assert wireless is initialized and invoke internal Multiboot wireless teardown under IRQ lock. */
#include "psz_nitro_arm_v3.h"

void MBi_EndWirelessLocked(void)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    if (!g_MbCommWorkD.wm_work->wm_initialized)
        OS_Terminate();
    MBi_ResetWirelessInternal();
    OS_RestoreInterrupts(prev_irq);
}
