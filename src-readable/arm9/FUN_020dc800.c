// FUN_020dc800 - readable. matched: src/arm9/FUN_020dc800.c
/* Decode a 20-byte obfuscated hotspot WEP-104 key into a 13-byte output via XOR mixing, permutation, and S-box. */
#include "psz_upper_v9.h"

u32 DwcAc_DecodeWep13(const u8 *encoded_in, u8 *decoded_out)
{
    u8 scratch[16];
    u8 *src_byte;
    u8 *perm_ptr;
    u32 checksum = 0;
    s32 idx;
    for (idx = 0; idx < DWC_AC_WEP13_LEN; idx++)
        decoded_out[idx] = encoded_in[idx] ^ encoded_in[DWC_AC_WEP13_LEN + idx % 7];
    for (idx = 0; idx < 7; idx++)
        decoded_out[idx + 3] ^= encoded_in[idx + DWC_AC_WEP13_LEN];
    for (idx = 0; idx < DWC_AC_WEP13_LEN; idx++)
        decoded_out[idx] ^= UPPER9_AC_KEY_TABLE_VOL(1)[idx];
    Upper9_CpuCopy8(decoded_out, scratch, DWC_AC_WEP13_LEN);
    perm_ptr = g_DwcAcWep13Perm;
    for (idx = 0, src_byte = scratch; idx < DWC_AC_WEP13_LEN; idx++)
        decoded_out[*perm_ptr++] = *src_byte++;
    for (idx = 0; idx < DWC_AC_WEP13_LEN; idx++)
        decoded_out[idx] ^= UPPER9_AC_KEY_TABLE_VOL(3)[idx];
    for (idx = 0; idx < DWC_AC_WEP13_LEN; idx++) {
        s32 byte_val = decoded_out[idx];
        decoded_out[idx] = (g_DwcAcWep13NibbleBox[(byte_val >> 4) & 15] << 4) | g_DwcAcWep13NibbleBox[byte_val & 15];
    }
    for (idx = 0; idx < 3; idx++) {
        decoded_out[idx] ^= decoded_out[idx + 6];
        decoded_out[idx + 3] ^= decoded_out[idx + 9];
        decoded_out[idx + 6] ^= decoded_out[idx + 3];
        decoded_out[idx + 9] ^= decoded_out[idx];
        checksum = decoded_out[idx] ^ decoded_out[12];
        decoded_out[12] = UPPER9_TO_U8(checksum);
    }
    return checksum;
}
