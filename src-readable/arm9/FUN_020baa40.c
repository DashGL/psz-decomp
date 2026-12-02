// FUN_020baa40 - readable. matched: src/arm9/FUN_020baa40.c
/* Compute the unread byte count currently queued in a circular RingBuffer. */
#include <psz_engine.h>

s32 RingBuf_GetUsedBytes(RingBuffer *rb)
{
    s32 cap = rb->capacity;

    return (cap + (rb->write_pos - rb->read_pos)) % cap;
}
