// FUN_0205fed0 - readable. matched: src/arm9/FUN_0205fed0.c
/* Register the Multiboot parent state callback with interrupts disabled. */
#include "psz_nitro_arm_v4.h"

void MB_CommSetParentStateCallback(u32 callback)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    g_MbParentWork->parent_callback = callback;
    OS_RestoreInterrupts(prev_irq);
}
