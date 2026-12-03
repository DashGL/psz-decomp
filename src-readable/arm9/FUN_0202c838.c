// FUN_0202c838 - readable. matched: src/arm9/FUN_0202c838.c
/* Initialize an RC4 stream-cipher state using the standard 256-byte key-scheduling algorithm. */
#include <psz_nns_arm_v2.h>

void CPSi_Rc4Init(CpsRc4Context *ctx, const u8 *key, s32 key_len)
{
    u8 cur_val;
    u8 *sbox = ctx->sbox;
    u8 key_byte, tmp_val;
    s32 idx;
    u8 swap_idx, key_idx;

    ctx->x = 0;
    ctx->y = 0;
    for (idx = 0; idx < CPS_RC4_SBOX_SIZE; idx++)
        sbox[idx] = NNS2_U8(idx);
    key_idx = 0;
    swap_idx = 0;
    for (idx = 0; idx < CPS_RC4_SBOX_SIZE; idx++) {
        cur_val = sbox[idx];
        key_byte = key[key_idx];
        key_idx++;
        swap_idx += cur_val + key_byte;
        tmp_val = sbox[swap_idx];
        if (key_idx >= key_len)
            key_idx = 0;
        sbox[idx] = tmp_val;
        sbox[swap_idx] = cur_val;
    }
}
