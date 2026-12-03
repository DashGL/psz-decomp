// FUN_0206c760 - readable. matched: src/arm9/FUN_0206c760.c
/* Write one character into a bounded formatted output stream if capacity remains, advancing cursor. */
#include "psz_nitro_arm_v3.h"

void STDi_PutCharToStream(STDOutStream *stream, char ch)
{
    if (stream->remaining) {
        *stream->cursor = ch;
        stream->remaining--;
    }
    stream->cursor++;
}
