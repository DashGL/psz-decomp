// FUN_020bab74 - readable. matched: src/arm9/FUN_020bab74.c
/* Reset both read and write cursors of a RingBuffer to zero. */
#include <psz_engine.h>

void RingBuf_ResetPositions(RingBuffer *rb)
{
    rb->read_pos = 0;
    rb->write_pos = 0;
}
