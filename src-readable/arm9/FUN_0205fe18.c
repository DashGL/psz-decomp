// FUN_0205fe18 - readable. matched: src/arm9/FUN_0205fe18.c
/* Update a running CRC-32 accumulator over data bytes using a 256-entry lookup table. */
#include "psz_nitro_arm_v4.h"

void MATH_CRC32Update(const u32 *table, u32 *crc_ctx, const u8 *data, u32 data_len)
{
    u32 crc_acc = *crc_ctx;
    u32 idx = 0;
    while (idx < data_len) {
        u8 octet = *data++;
        idx++;
        crc_acc = table[(crc_acc ^ octet) & MATH_CRC_BYTE_MASK]
            ^ (crc_acc >> MATH_CRC_BYTE_SHIFT);
    }
    *crc_ctx = crc_acc;
}
