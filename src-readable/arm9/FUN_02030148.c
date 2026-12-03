// FUN_02030148 - readable. matched: src/arm9/FUN_02030148.c
/* Release one recursion level of the WCM DCF mutex and wake waiting threads when unlocked. */
#include "psz_arm_tail_v1.h"

void WCMi_UnlockDcfMutex(At1WcmDcfMutex *mutex)
{
    if (mutex->owner_tag == WCM_MAIN_THREAD_TAG_ADDR) {
        --mutex->lock_count;
        if (!mutex->lock_count) {
            mutex->owner_tag = 0;
            OS_WakeupThreadDirect(mutex);
        }
    }
}
