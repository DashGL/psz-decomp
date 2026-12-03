// FUN_02066378 - readable. matched: src/arm9/FUN_02066378.c
/* Pop and return the head thread from an OSThreadQueue, updating queue links accordingly. */
#include "psz_nitro_arm_v4.h"

OSThread *OSi_PopThreadQueue(OSThreadQueue *queue)
{
    OSThread *head_thread = queue->head;
    if (head_thread) {
        OSThread *next_thread = head_thread->link_next;
        queue->head = next_thread;
        if (next_thread)
            next_thread->link_prev = 0;
        else {
            queue->tail = 0;
            head_thread->queue = 0;
        }
    }
    return head_thread;
}
