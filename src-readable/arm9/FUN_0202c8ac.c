// FUN_0202c8ac - readable. matched: src/arm9/FUN_0202c8ac.c
/* Encrypt or decrypt a byte buffer in place with the RC4 pseudo-random keystream. */
#include <psz_nns_arm_v2.h>

void CPSi_Rc4Crypt(CpsRc4Context *ctx, u8 *data, s32 data_len)
{
    s32 pos;
    u8 idx_x = ctx->x;
    u8 idx_y = ctx->y;
    u8 *sbox = ctx->sbox;

    for (pos = 0; pos < data_len; ++pos) {
        u8 val_x;
        u8 val_y;
        idx_x = NNS2_U8(idx_x + 1);
        val_x = sbox[idx_x];
        idx_y = NNS2_U8(idx_y + val_x);
        val_y = sbox[idx_y];
        sbox[idx_x] = val_y;
        sbox[idx_y] = val_x;
        data[pos] ^= sbox[NNS2_U8(val_x + val_y)];
    }
    ctx->x = idx_x;
    ctx->y = idx_y;
}
