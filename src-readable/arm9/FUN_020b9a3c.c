// FUN_020b9a3c - readable. matched: src/arm9/FUN_020b9a3c.c
/* Initialize a word-array RC4 state from a key (clamped to 16 bytes) and pre-shift S-box entries by 24 bits. */
#include "psz_arm9_final_d.h"

void FdRc4Word_Init(FdRc4WordCtx *ctx, u8 *key, u32 key_len)
{
    u32 *sbox;
    int idx;
    u32 key_pos, swap_idx;

    if (key_len > FD_RC4_MAX_KEY_LEN)
        key_len = FD_RC4_MAX_KEY_LEN;
    ctx->idx_x = 0;
    ctx->idx_y = 0;
    sbox = ctx->sbox;
    for (idx = 0; idx < FD_RC4_SBOX_LEN; idx++)
        sbox[idx] = idx;
    swap_idx = 0;
    key_pos = 0;
    for (idx = 0; idx < FD_RC4_SBOX_LEN; idx++) {
        u32 cur = sbox[idx];
        swap_idx = (swap_idx + (cur + key[key_pos])) & FD_RC4_SBOX_MASK;
        key_pos++;
        if (key_pos == key_len)
            key_pos = 0;
        sbox[idx] = sbox[swap_idx];
        sbox[swap_idx] = cur;
    }
    for (idx = 0; idx < FD_RC4_SBOX_LEN; idx++)
        sbox[idx] <<= 24;
}
