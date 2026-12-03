// FUN_020d943c - readable. matched: src/arm9/FUN_020d943c.c
/* Write one byte to a ServerBrowsing output cursor and advance both cursor and byte count. */
#include "psz_upper_v3.h"

void SbBuffer_WriteByte(u8 **cursor, u32 byte_val, u32 *written_count)
{
    **cursor = byte_val;
    (*written_count)++;
    (*cursor)++;
}
