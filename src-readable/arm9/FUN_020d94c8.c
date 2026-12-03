// FUN_020d94c8 - readable. matched: src/arm9/FUN_020d94c8.c
/* Copy a byte range into a ServerBrowsing output cursor and advance both cursor and byte count. */
#include "psz_upper_v3.h"

void SbBuffer_WriteBytes(u8 **cursor, const void *src, u32 length, u32 *written_count)
{
    Upper_MemCpy(*cursor, src, length);
    *written_count += length;
    *cursor += length;
}
