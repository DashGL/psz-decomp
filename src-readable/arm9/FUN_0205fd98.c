// FUN_0205fd98 - readable. matched: src/arm9/FUN_0205fd98.c
/* Update a running reflected CRC-16 state across a byte buffer using a lookup table. */
#include <psz_nns_g3d.h>

void MATH_CRC16Update(const u16 *table, u16 *state, const u8 *data, u32 length)
{
    u32 crc_acc = *state;
    u32 byte_idx;

    for (byte_idx = 0; byte_idx < length; byte_idx++) {
        u32 table_idx = (crc_acc ^ *data++) << 24;
        crc_acc = (crc_acc >> 8) ^ table[table_idx >> 24];
    }
    *state = NNS3D_U16_VAL(crc_acc);
}
