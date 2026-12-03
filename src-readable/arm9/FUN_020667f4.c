// FUN_020667f4 - readable. matched: src/arm9/FUN_020667f4.c
/* Terminate the currently executing thread by disabling interrupts and invoking thread kill. */
#include <psz_nitro_arm_v2.h>

void OS_ExitThread(void)
{
    OS_DisableInterrupts();
    OSi_KillThreadWithPriority(g_OSThreadInfoRef.current, 0);
}
