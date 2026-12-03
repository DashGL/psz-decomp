// FUN_02067350 - readable. matched: src/arm9/FUN_02067350.c
/* Unlink a mutex from its owning thread's doubly linked mutex ownership queue. */
#include "psz_nitro_arm_v4.h"

void OSi_RemoveMutexFromQueue(OSThread *thread, OSMutex *mutex)
{
    OSMutex *next_mutex = mutex->link_next;
    OSMutex *prev_mutex = mutex->link_prev;
    if (!next_mutex)
        thread->mutex_tail = prev_mutex;
    else
        next_mutex->link_prev = prev_mutex;
    if (!prev_mutex)
        thread->mutex_head = next_mutex;
    else
        prev_mutex->link_next = next_mutex;
}
