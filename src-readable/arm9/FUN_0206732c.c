// FUN_0206732c - readable. matched: src/arm9/FUN_0206732c.c
/* Append an OSMutex to the tail of a thread's doubly-linked owned mutex queue. */
#include <psz_nitro_arm_v2.h>

void OSi_EnqueueTail(OSThread *thread, OSMutex *mutex)
{
    OSMutex *prev_tail = thread->mutex_queue.tail;

    if (!prev_tail)
        thread->mutex_queue.head = mutex;
    else
        prev_tail->link.next = mutex;

    mutex->link.prev = prev_tail;
    mutex->link.next = 0;
    thread->mutex_queue.tail = mutex;
}
