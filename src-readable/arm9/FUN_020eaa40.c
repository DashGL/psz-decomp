// FUN_020eaa40 - readable. matched: src/arm9/FUN_020eaa40.c
/* Pack and scramble a 43-bit Nintendo WFC user ID using nibble S-box and byte perm. */
#include "psz_upper_v6.h"

u64 DwcNvram_ScrambleUserIdBits(u32 field_a, u32 field_b, u32 field_c, u32 field_d)
{
    DwcU64Words acc;
    DwcU64Words scratch;
    s32 byte_idx;
    acc.u64_val = (UPPER6_TO_U64(field_d) & 3ULL)
        | ((UPPER6_TO_U64(field_c) & 1ULL) << 2)
        | ((UPPER6_TO_U64(field_b) & 0xffffffULL) << 3)
        | ((UPPER6_TO_U64(field_a) & 0xffffULL) << 27);
    for (byte_idx = 0; byte_idx < 6; byte_idx++)
        acc.u8_val[byte_idx] ^= DWC_NVRAM_SCRAMBLE_XOR_A;
    for (byte_idx = 0; byte_idx < 5; byte_idx++) {
        u8 cur_byte = acc.u8_val[byte_idx];
        acc.u8_val[byte_idx] = UPPER6_TO_U8(
            (g_DwcScrambleSbox[(UPPER6_SHIFT_RIGHT_S32(cur_byte, 4)) & 0xf] << 4)
            | g_DwcScrambleSbox[cur_byte & 0xf]);
    }
    MI_CpuCopy8(&acc, &scratch, 8);
    for (byte_idx = 0; byte_idx < 5; byte_idx++)
        acc.u8_val[g_DwcScramblePerm[byte_idx]] = scratch.u8_val[byte_idx];
    acc.u8_val[7] = 0;
    acc.u8_val[6] = 0;
    acc.u8_val[5] &= 7;
    acc.u64_val <<= 1;
    acc.u8_val[0] |= (UPPER6_SHIFT_RIGHT_S32(acc.u8_val[5], 3) & 1);
    for (byte_idx = 0; byte_idx < 6; byte_idx++)
        acc.u8_val[byte_idx] ^= DWC_NVRAM_SCRAMBLE_XOR_B;
    acc.u8_val[7] = 0;
    acc.u8_val[6] = 0;
    acc.u8_val[5] &= 7;
    return acc.u64_val;
}
