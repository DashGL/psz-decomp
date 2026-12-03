// FUN_0205fe54 - readable. matched: src/arm9/FUN_0205fe54.c
/* Compute an 8-bit CRC over a byte buffer using a precomputed CRC-8 table. */
#include "psz_nitro_arm_v4.h"

u32 MATH_CalcCRC8(const void *table, const void *data, u32 data_len)
{
    u8 crc_acc = 0;
    MATH_CRC8Update(table, &crc_acc, data, data_len);
    return crc_acc;
}
