// FUN_020300f8 - readable. matched: src/arm9/FUN_020300f8.c
/* Try to acquire the WCM DCF recursive mutex for the main thread tag, returning 1 on success. */
#include "psz_arm_tail_v1.h"

int WCMi_TryLockDcfMutex(At1WcmDcfMutex *mutex)
{
    if (!mutex->owner_tag) {
        mutex->owner_tag = AT1_U32(g_WcmMainThreadTag);
        mutex->lock_count++;
        return 1;
    }
    if (mutex->owner_tag != AT1_U32(g_WcmMainThreadTag))
        return 0;
    mutex->lock_count++;
    return 1;
}
