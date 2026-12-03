// FUN_02018878 - readable. matched: src/arm9/FUN_02018878.c
/* Read a specified number of MSB-first bits from a NitroSystem 2D glyph bit stream. */
#include <psz_sdk_arm_v2.h>

u32 NNSi_G2dBitReaderRead(NnsV2G2dBitReader *reader, s32 bit_count)
{
    s32 cur_avail = reader->available_bits;
    u32 cur_byte = reader->bits;
    s32 accum_bits;

    if (cur_avail < bit_count) {
        s32 needed = bit_count - cur_avail;
        reader->bits = *reader->src++;
        reader->available_bits = 8;
        accum_bits = NNS_V2_S32(NNSi_G2dBitReaderRead(reader, needed) | (cur_byte << needed));
    } else {
        s32 leftover = cur_avail - bit_count;
        accum_bits = NNS_V2_S32(cur_byte >> leftover);
        reader->available_bits = NNS_V2_S8(leftover);
    }
    return NNS_V2_U32(accum_bits & (0xff >> (8 - bit_count)));
}
