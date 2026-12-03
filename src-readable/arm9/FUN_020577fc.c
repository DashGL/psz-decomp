// FUN_020577fc - readable. matched: src/arm9/FUN_020577fc.c
/* Feed input bytes into an incremental MD5 context, transforming full 64-byte blocks. */
#include "psz_nitro_arm_v5.h"

void MATH_MD5Update(MATHMD5Context *ctx, const u8 *input, u32 length)
{
    u32 low_count = N5_U32(ctx->count);
    u32 buf_off = low_count & MATH_MD5_BLOCK_MASK;
    u32 space_left;
    ctx->count += length;
    space_left = MATH_MD5_BLOCK_SIZE - buf_off;
    if (space_left > length) {
        if (length == 0)
            return;
        MI_CpuCopy8(input, ctx->buf + buf_off, length);
        return;
    }
    MI_CpuCopy8(input, ctx->buf + buf_off, space_left);
    MATHi_MD5Transform(ctx);
    length -= space_left;
    {
        s32 full_blocks = N5_S32(length >> 6);
        const u8 *src_ptr = input + space_left;
        while (full_blocks > 0) {
            MI_CpuCopy8(src_ptr, ctx->buf, MATH_MD5_BLOCK_SIZE);
            src_ptr += MATH_MD5_BLOCK_SIZE;
            MATHi_MD5Transform(ctx);
            full_blocks--;
        }
        if (length & MATH_MD5_BLOCK_MASK)
            MI_CpuCopy8(src_ptr, ctx->buf, length & MATH_MD5_BLOCK_MASK);
    }
}
