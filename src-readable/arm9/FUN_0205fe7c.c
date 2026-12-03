// FUN_0205fe7c - readable. matched: src/arm9/FUN_0205fe7c.c
/* Compute a 16-bit CRC over a byte buffer using a precomputed CRC-16 table. */
#include "psz_nitro_arm_v4.h"

u32 MATH_CalcCRC16(const void *table, const void *data, u32 data_len)
{
    u16 crc_acc = 0;
    MATH_CRC16Update(table, &crc_acc, data, data_len);
    return crc_acc;
}
