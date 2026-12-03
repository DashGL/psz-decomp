// FUN_020669c8 - readable. matched: src/arm9/FUN_020669c8.c
/* Return nonzero if the given OSThread has reached the terminated state. */
#include <psz_nitro_arm_v2.h>

s32 OS_IsThreadTerminated(const OSThread *thread)
{
    return thread->state == OS_THREAD_STATE_TERMINATED;
}
