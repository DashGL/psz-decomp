// FUN_02066814 - readable. matched: src/arm9/FUN_02066814.c
/* Switch a terminating thread onto the OS idle stack to run exit teardown, or exit directly. */
#include "psz_nitro_arm_v4.h"

void OSi_KillThreadWithPriority(OSThread *thread, s32 exit_arg)
{
    if (g_OsThreadSysKill.idle_stack_top) {
        OS_InitContext(thread, N4_PTR(OSi_ExitThread_ArgSpecified),
            g_OsThreadSysKill.idle_stack_top);
        thread->exit_arg = exit_arg;
        thread->cpsr |= OS_CPSR_IRQ_DISABLE_BIT;
        thread->state = OS_THREAD_STATE_READY;
        OS_LoadContext(thread, 1);
        return;
    }
    OSi_ExitThread_ArgSpecified(exit_arg);
}
