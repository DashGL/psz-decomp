// FUN_0205fea4 - readable. matched: src/arm9/FUN_0205fea4.c
/* Compute a standard inverted CRC-32 over a byte buffer using a 256-entry lookup table. */
#include "psz_nitro_arm_v4.h"

u32 MATH_CalcCRC32(const u32 *table, const u8 *data, u32 data_len)
{
    u32 crc_acc = MATH_CRC32_INIT_VALUE;
    MATH_CRC32Update(table, &crc_acc, data, data_len);
    return ~crc_acc;
}
