// FUN_02066998 - readable. matched: src/arm9/FUN_02066998.c
/* Block the calling thread until the target thread enters the terminated state. */
#include <psz_nitro_arm_v2.h>

void OS_JoinThread(OSThread *thread)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();

    if (thread->state != OS_THREAD_STATE_TERMINATED)
        OS_SleepThread(&thread->join_queue);

    OS_RestoreInterrupts(prev_irq);
}
