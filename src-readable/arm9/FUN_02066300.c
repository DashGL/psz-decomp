// FUN_02066300 - readable. matched: src/arm9/FUN_02066300.c
/* Insert a thread node into a priority-sorted doubly-linked thread queue, ignoring duplicate insertion. */
#include "psz_arm9_final_b.h"

void OSi_InsertThreadToList(FbThreadQueue *queue, u32 thread)
{
    u32 cursor, prev_node;

    for (cursor = queue->head; cursor && FB_THREAD_PRIO(cursor) <= FB_THREAD_PRIO(thread);
         cursor = FB_THREAD_NEXT(cursor)) {
        if (cursor == thread)
            return;
    }

    if (!cursor) {
        u32 tail_node = queue->tail;

        if (!tail_node)
            queue->head = thread;
        else
            FB_THREAD_NEXT(tail_node) = thread;
        FB_THREAD_PREV(thread) = tail_node;
        FB_THREAD_NEXT(thread) = 0;
        queue->tail = thread;
        return;
    }

    prev_node = FB_THREAD_PREV(cursor);
    if (!prev_node)
        queue->head = thread;
    else
        FB_THREAD_NEXT(prev_node) = thread;
    FB_THREAD_PREV(thread) = prev_node;
    FB_THREAD_NEXT(thread) = cursor;
    FB_THREAD_PREV(cursor) = thread;
}
