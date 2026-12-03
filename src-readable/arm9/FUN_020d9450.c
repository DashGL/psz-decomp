// FUN_020d9450 - readable. matched: src/arm9/FUN_020d9450.c
/* Write a 32-bit unsigned integer byte-by-byte into a cursor buffer and advance by 4. */
#include "psz_upper_v5.h"

void SbBuffer_WriteU32(u8 **cursor_ptr, u32 word_val, u32 *written_len)
{
    u8 *dst_bytes = *cursor_ptr;
    const u8 *src_bytes = UPPER5_U32_BYTES(word_val);
    dst_bytes[0] = src_bytes[0];
    dst_bytes[1] = src_bytes[1];
    dst_bytes[2] = src_bytes[2];
    dst_bytes[3] = src_bytes[3];
    *written_len += 4;
    *cursor_ptr += 4;
}
