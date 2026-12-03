// FUN_020c7864 - readable. matched: src/arm9/FUN_020c7864.c
/* Sleep the current thread by forwarding directly to OS_Sleep. */
#include "psz_upper_v1.h"

void GsThread_SleepMs(void *duration)
{
    Upper_OsSleep(duration);
}
