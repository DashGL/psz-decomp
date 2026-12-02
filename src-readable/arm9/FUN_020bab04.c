// FUN_020bab04 - readable. matched: src/arm9/FUN_020bab04.c
/* Restore the RingBuffer read cursor back to the previously saved mark position. */
#include <psz_engine.h>

void RingBuf_RollbackRead(RingBuffer *rb)
{
    rb->read_pos = rb->mark_pos;
}
