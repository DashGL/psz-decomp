// FUN_020c7930 - readable. matched: src/arm9/FUN_020c7930.c
/* Pack up to three input bytes into four 6-bit GameSpy Base64 symbol indices. */
#include "psz_upper_v7.h"

void GsBase64_EncodeBlock(const s8 *src_bytes, u8 *dst_sextets, s32 byte_count)
{
    u8 in_bytes[4];
    s32 byte_idx;
    for (byte_idx = 0; byte_idx < byte_count; byte_idx++)
        in_bytes[byte_idx] = UPPER7_TO_U8(src_bytes[byte_idx]);
    for (; byte_idx < 3; byte_idx++)
        in_bytes[byte_idx] = 0;
    dst_sextets[0] = UPPER7_TO_U8(in_bytes[0] >> 2);
    dst_sextets[1] = UPPER7_TO_U8(((in_bytes[0] & GS_BASE64_MASK_2BIT) << 4) | (in_bytes[1] >> 4));
    dst_sextets[2] = UPPER7_TO_U8(((in_bytes[1] & GS_BASE64_MASK_4BIT) << 2) | (in_bytes[2] >> 6));
    dst_sextets[3] = UPPER7_TO_U8(in_bytes[2] & GS_BASE64_MASK_6BIT);
}
