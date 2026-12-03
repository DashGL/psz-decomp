// FUN_020dc740 - readable. matched: src/arm9/FUN_020dc740.c
/* Decode a 32-character obfuscated hotspot credential into a 24-byte key using Base64, XOR masks, and a permutation. */
#include "psz_upper_v9.h"

void DwcAc_DecodeWep24(const u8 *encoded_in, u8 *decoded_out)
{
    DwcAcWep24Perm perm = g_DwcAcWep24Perm;
    s32 idx;
    DwcAc_Base64Decode(encoded_in, decoded_out, DWC_AC_WEP24_IN_LEN, DWC_AC_WEP24_OUT_LEN);
    for (idx = 0; idx < DWC_AC_WEP24_OUT_LEN; idx++)
        decoded_out[idx] ^= g_DwcAcKeyTables.key2[idx];
    for (idx = 0; idx < DWC_AC_WEP24_OUT_LEN; idx++) {
        u8 prev = UPPER9_TO_U8(idx);
        u8 cur = prev;
        u8 carry = decoded_out[idx];
        while (perm.bytes[cur] != 0xff) {
            u8 next = perm.bytes[cur];
            u8 saved = decoded_out[next];
            decoded_out[perm.bytes[prev]] = carry;
            perm.bytes[cur] = 0xff;
            carry = saved;
            prev = next;
            cur = next;
        }
    }
    for (idx = 0; idx < DWC_AC_WEP24_OUT_LEN; idx++)
        decoded_out[idx] ^= g_DwcAcKeyTables.key0[idx];
}
