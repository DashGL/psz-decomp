// FUN_02066d30 - readable. matched: src/arm9/FUN_02066d30.c
/* Install a thread-switch hook callback with interrupts disabled and return the prior hook. */
#include "psz_nitro_arm_v4.h"

u32 OS_SetSwitchThreadCallback(u32 callback)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    u32 prev_callback = g_OsThreadSys.switch_callback;
    g_OsThreadSys.switch_callback = callback;
    OS_RestoreInterrupts(prev_irq);
    return prev_callback;
}
