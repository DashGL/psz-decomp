// FUN_020de90c - readable. matched: src/arm9/FUN_020de90c.c
/* Set the DWC HTTP abort flag under its mutex and wake/terminate the worker thread if active. */
#include "psz_upper_v5.h"

void DwcHttp_AbortRequest(DwcHttpWork *http)
{
    if (http->state == DWC_HTTP_STATE_ACTIVE) {
        Upper5_OsLockMutex(http->mutex);
        http->abort_flag = 1;
        Upper5_OsUnlockMutex(http->mutex);
        if (http->thread_active)
            Upper5_OsWakeupOrKillThread(http->thread_obj);
    }
}
