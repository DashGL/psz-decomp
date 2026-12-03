// FUN_020c78ec - readable. matched: src/arm9/FUN_020c78ec.c
/* Decode 2 to 4 six-bit Base64 values into 1 to 3 output bytes. */
#include "psz_upper_v2.h"

void GsBase64_DecodeBlock(const s8 *sextets, u8 *out_bytes, s32 sextet_count)
{
    if (sextet_count >= 2)
        out_bytes[0] = UPPER2_B64_DEC0(sextets[0], sextets[1]);
    if (sextet_count >= 3)
        out_bytes[1] = UPPER2_B64_DEC1(sextets[1], sextets[2]);
    if (sextet_count >= 4)
        out_bytes[2] = UPPER2_B64_DEC2(sextets[2], sextets[3]);
}
