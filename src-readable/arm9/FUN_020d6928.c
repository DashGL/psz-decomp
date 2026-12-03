// FUN_020d6928 - readable. matched: src/arm9/FUN_020d6928.c
/* Encrypt a QR2 challenge buffer in place using an RC4-derived keystream cipher. */
#include "psz_upper_v8.h"

void Qr2_EncryptChallenge(const u8 *key, s32 key_len, u8 *data, s32 data_len)
{
    u8 sbox[QR2_RC4_SBOX_SIZE];
    s16 idx;
    for (idx = 0; idx < QR2_RC4_SBOX_SIZE; idx++)
        sbox[idx] = idx;
    u8 key_idx = 0;
    u8 swap_idx = 0;
    for (idx = 0; idx < QR2_RC4_SBOX_SIZE; idx++) {
        swap_idx = (sbox[idx] + key[key_idx] + swap_idx) % QR2_RC4_SBOX_SIZE;
        key_idx = (key_idx + 1) % key_len;
        Qr2_SwapBytes(&sbox[idx], &sbox[swap_idx]);
    }
    key_idx = 0;
    swap_idx = 0;
    for (idx = 0; idx < data_len; idx++) {
        u8 out_idx;
        key_idx = (key_idx + data[idx] + 1) % QR2_RC4_SBOX_SIZE;
        swap_idx = (sbox[key_idx] + swap_idx) % QR2_RC4_SBOX_SIZE;
        Qr2_SwapBytes(&sbox[key_idx], &sbox[swap_idx]);
        out_idx = (sbox[key_idx] + sbox[swap_idx]) % QR2_RC4_SBOX_SIZE;
        data[idx] ^= sbox[out_idx];
    }
}
