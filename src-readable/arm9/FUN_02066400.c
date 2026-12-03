// FUN_02066400 - readable. matched: src/arm9/FUN_02066400.c
/* Pop and return the head OSMutex from a thread's owned mutex queue. */
#include <psz_nitro_arm_v2.h>

OSMutex *OSi_RemoveMutexLinkFromQueue(OSMutexQueue *queue)
{
    OSMutex *head_mutex = queue->head;

    if (head_mutex) {
        OSMutex *next_mutex = head_mutex->link.next;
        queue->head = next_mutex;
        if (next_mutex)
            next_mutex->link.prev = 0;
        else
            queue->tail = 0;
    }
    return head_mutex;
}
