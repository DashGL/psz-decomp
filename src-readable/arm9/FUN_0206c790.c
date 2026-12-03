// FUN_0206c790 - readable. matched: src/arm9/FUN_0206c790.c
/* Write a repeated pad character into a bounded output stream up to remaining capacity. */
#include "psz_nitro_arm_v3.h"

void STDi_PutRepeatCharToStream(STDOutStream *stream, char ch, u32 repeat_count)
{
    if (N3_S32(repeat_count) > 0) {
        u32 idx;
        u32 write_len = stream->remaining;
        if (write_len > repeat_count)
            write_len = repeat_count;
        for (idx = 0; idx < write_len; idx++)
            stream->cursor[idx] = ch;
        stream->remaining -= write_len;
        stream->cursor += repeat_count;
    }
}
