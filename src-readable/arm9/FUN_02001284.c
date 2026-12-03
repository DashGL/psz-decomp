// FUN_02001284 - readable. matched: src/arm9/FUN_02001284.c
/* Flush a buffered stdio stream (or all streams when NULL) and reset its read/write buffer state (fflush). */
#include "psz_sdk_arm_v4.h"

s32 MSL_Fflush(MslV4FileStream *stream)
{
    if (!stream)
        return MSL_V4_FlushAllStreams();
    if (stream->error || !stream->file_state)
        return -1;
    if (stream->io_mode == 1)
        return 0;
    if (stream->io_state >= 3)
        stream->io_state = 2;
    if (stream->io_state == 2)
        stream->unread_len = 0;
    if (stream->io_state != 1) {
        stream->io_state = 0;
        return 0;
    }
    {
        s32 flush_err = MSL_V4_FlushBuffer(stream, 0);
        s32 zero = 0;
        if (flush_err) {
            stream->error = 1;
            stream->unread_len = zero;
            return zero - 1;
        }
        stream->io_state = 0;
        stream->buffer_len = zero;
        stream->unread_len = zero;
        return zero;
    }
}
