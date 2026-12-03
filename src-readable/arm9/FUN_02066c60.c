// FUN_02066c60 - readable. matched: src/arm9/FUN_02066c60.c
/* Return the scheduling priority of an OSThread. */
#include <psz_nitro_arm_v2.h>

u32 OS_GetThreadPriority(const OSThread *thread)
{
    return thread->priority;
}
