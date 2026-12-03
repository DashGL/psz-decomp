// FUN_020c61ec - readable. matched: src/arm9/FUN_020c61ec.c
/* Run DS Protect reverse-order RC4 key-scheduling algorithm over a 256-byte S-box. */
#include "psz_arm9_final_d.h"

void FdDsProtect_Rc4Init(FdDsProtectRc4Ctx *ctx, const u8 *key, u32 key_len)
{
    u32 key_pos = 0;
    u32 swap_idx = 0;
    int idx;

    ctx->idx_x = 0;
    ctx->idx_y = 0;
    for (idx = 0; idx < FD_RC4_SBOX_LEN; idx++)
        ctx->sbox[idx] = FD_AS_U8(idx);
    for (idx = FD_RC4_SBOX_LEN - 1; idx >= 0; idx--) {
        u8 cur = ctx->sbox[idx];
        u8 other;
        swap_idx = (swap_idx + key[key_pos] + cur) & FD_RC4_SBOX_MASK;
        other = ctx->sbox[swap_idx];
        ctx->sbox[swap_idx] = cur;
        ctx->sbox[idx] = other;
        if (++key_pos >= key_len)
            key_pos = 0;
    }
}
