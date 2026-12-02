// FUN_0205fd54 - readable. matched: src/arm9/FUN_0205fd54.c
/* Populate a 256-entry LSB-first CRC-16 lookup table for the given generator polynomial. */
#include <psz_nns_g3d.h>

void MATH_CRC16InitTable(u16 *table, u32 poly)
{
    u32 crc_acc, bit_idx, byte_idx;

    for (byte_idx = 0; byte_idx < MATH_CRC_TABLE_LEN; byte_idx++) {
        crc_acc = byte_idx;
        for (bit_idx = 0; bit_idx < MATH_CRC_BITS_PER_BYTE; bit_idx++) {
            if (crc_acc & 1)
                crc_acc = poly ^ (crc_acc >> 1);
            else
                crc_acc >>= 1;
        }
        table[byte_idx] = crc_acc;
    }
}
