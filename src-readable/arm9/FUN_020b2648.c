// FUN_020b2648 - readable. matched: src/arm9/FUN_020b2648.c
/* Compact non-negative room IDs in the expansion queue and return non-zero if any remain. */
#include <psz_ui_v2.h>

s32 RoomQueue_CompactActive(RoomQueue *queue)
{
    s32 scratch[ROOM_QUEUE_MAX_SLOTS];
    s32 orig_count = queue->count;
    s32 idx;

    for (idx = 0; idx < orig_count; idx++)
        scratch[idx] = queue->entries[idx];
    queue->count = 0;
    for (idx = 0; idx < orig_count; idx++) {
        if (scratch[idx] >= 0) {
            queue->entries[queue->count] = scratch[idx];
            queue->count++;
        }
    }
    return queue->count > 0;
}
