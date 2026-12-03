// FUN_020663ac - readable. matched: src/arm9/FUN_020663ac.c
/* Remove a specific OSThread from a doubly-linked OSThreadQueue if present. */
#include <psz_nitro_arm_v2.h>

OSThread *OSi_RemoveSpecifiedThreadFromQueue(OSThreadQueue *queue, OSThread *target)
{
    OSThread *cursor = queue->head;

    while (cursor) {
        OSThread *next_thread = cursor->link.next;
        if (cursor == target) {
            OSThread *prev_thread = cursor->link.prev;
            if (queue->head == cursor)
                queue->head = next_thread;
            else
                prev_thread->link.next = next_thread;
            if (queue->tail == cursor)
                queue->tail = prev_thread;
            else
                next_thread->link.prev = prev_thread;
            break;
        }
        cursor = next_thread;
    }
    return cursor;
}
