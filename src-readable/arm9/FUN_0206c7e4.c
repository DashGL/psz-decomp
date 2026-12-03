// FUN_0206c7e4 - readable. matched: src/arm9/FUN_0206c7e4.c
/* Copy up to remaining capacity bytes from src_text into a bounded output stream, advancing cursor. */
#include "psz_nitro_arm_v3.h"

void STDi_PutStringToStream(STDByteOutStream *stream, const s8 *src_text, s32 copy_count)
{
    u32 write_len;
    u32 idx;

    if (copy_count <= 0)
        return;
    write_len = N3_MIN_U32(stream->remaining, N3_U32(copy_count));
    for (idx = 0; idx < write_len; idx++)
        stream->cursor[idx] = N3_U8(src_text[idx]);
    stream->remaining -= write_len;
    stream->cursor += copy_count;
}
