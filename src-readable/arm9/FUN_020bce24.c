// FUN_020bce24 - readable. matched: src/arm9/FUN_020bce24.c
/* Advance the CommandStream cursor by 4 * input[0] bytes and invoke its callback. */
#include <psz_engine.h>

void CommandStream_Dispatch(CommandStream *stream, u8 *input)
{
    stream->cursor += input[0] * RINGBUF_PKT_WORD_SIZE;
    stream->callback(input);
}
