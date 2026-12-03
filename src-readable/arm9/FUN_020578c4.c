// FUN_020578c4 - readable. matched: src/arm9/FUN_020578c4.c
/* Finalize an MD5 context with padding and bit length, copy the 16-byte digest, and zero state. */
#include "psz_nitro_arm_v5.h"

void MATH_MD5GetHash(void *digest, MATHMD5Context *ctx)
{
    u64 total_bits = ctx->count << 3;
    u32 buf_off;
    u32 pad_len;
    MATH_MD5Update(ctx, g_MathMd5PadByte, 1);
    buf_off = ctx->count & MATH_MD5_BLOCK_MASK;
    pad_len = MATH_MD5_BLOCK_SIZE - buf_off;
    if (pad_len < MATH_MD5_LEN_TAIL_BYTES) {
        MI_CpuFill8(ctx->buf + buf_off, 0, pad_len);
        MATHi_MD5Transform(ctx);
        buf_off = 0;
        pad_len = MATH_MD5_BLOCK_SIZE;
    }
    if (pad_len > MATH_MD5_LEN_TAIL_BYTES)
        MI_CpuFill8(ctx->buf + buf_off, 0, pad_len - MATH_MD5_LEN_TAIL_BYTES);
    N5_MD5_BUF_U32(ctx, MATH_MD5_PAD_LEN_OFF) = N5_U32(total_bits);
    N5_MD5_BUF_U32(ctx, MATH_MD5_PAD_LEN_OFF + 4) = N5_U32(total_bits >> 32);
    MATHi_MD5Transform(ctx);
    MI_CpuCopy8(ctx, digest, MATH_MD5_DIGEST_SIZE);
    MI_CpuFill8(ctx, 0, MATH_MD5_CTX_SIZE);
}
