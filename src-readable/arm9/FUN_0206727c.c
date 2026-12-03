// FUN_0206727c - readable. matched: src/arm9/FUN_0206727c.c
/* Release all mutexes currently owned by a thread and wake threads waiting on each mutex. */
#include "psz_nitro_arm_v4.h"

void OSi_UnlockAllMutex(OSThread *thread)
{
    if (thread->mutex_head) {
        do {
            OSMutex *owned_mutex = OSi_RemoveMutexLinkFromQueue(&thread->mutex_head);
            owned_mutex->count = 0;
            owned_mutex->thread = 0;
            OS_WakeupThread(&owned_mutex->queue);
        } while (thread->mutex_head);
    }
}
