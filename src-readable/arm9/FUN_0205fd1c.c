// FUN_0205fd1c - readable. matched: src/arm9/FUN_0205fd1c.c
/* Update a running CRC-8 state across a byte buffer using a precomputed lookup table. */
#include <psz_nns_g3d.h>

void MATH_CRC8Update(const u8 *table, u8 *state, const u8 *data, u32 length)
{
    u8 crc_acc = *state;
    u32 byte_idx;

    for (byte_idx = 0; byte_idx < length; byte_idx++)
        crc_acc = table[NNS3D_U8_VAL(crc_acc ^ *data++)];
    *state = crc_acc;
}
