// FUN_02057d80 - readable. matched: src/arm9/FUN_02057d80.c
/* Feed input bytes into a streaming SHA-1 context, dispatching aligned 64-byte blocks to the transform callback. */
#include "psz_arm_tail_v1.h"

void AT1_MATH_SHA1Update(At1MathSha1Ctx *ctx, const u8 *data, u32 len)
{
    u8 *block = ctx->block;
    u32 new_lo;
    u32 buffered;

    if (!len)
        return;
    new_lo = ctx->count_lo + (len << 3);
    if (new_lo < ctx->count_lo)
        ctx->count_hi++;
    ctx->count_hi += len >> 29;
    ctx->count_lo = new_lo;
    buffered = ctx->buffered;
    if (buffered) {
        if (buffered + len >= MATH_SHA1_BLOCK_SIZE) {
            u32 fill_len = MATH_SHA1_BLOCK_SIZE - buffered;
            AT1_MI_CpuCopy8(data, block + buffered, fill_len);
            len -= fill_len;
            data += fill_len;
            g_MathSha1ProcessBlockFn(ctx, block, MATH_SHA1_BLOCK_SIZE);
            ctx->buffered = 0;
        } else {
            AT1_MI_CpuCopy8(data, block + buffered, len);
            ctx->buffered += len;
            return;
        }
    }
    if (len >= MATH_SHA1_BLOCK_SIZE) {
        u32 full_bytes = len & ~MATH_SHA1_BLOCK_MASK;
        len -= full_bytes;
        if ((AT1_U32(data) & 3) == 0) {
            g_MathSha1ProcessBlockFn(ctx, data, full_bytes);
            data += full_bytes;
        } else {
            do {
                AT1_MI_CpuCopy8(data, block, MATH_SHA1_BLOCK_SIZE);
                data += MATH_SHA1_BLOCK_SIZE;
                g_MathSha1ProcessBlockFn(ctx, block, MATH_SHA1_BLOCK_SIZE);
                full_bytes -= MATH_SHA1_BLOCK_SIZE;
            } while (AT1_INT(full_bytes) > 0);
        }
    }
    ctx->buffered = len;
    if (len)
        AT1_MI_CpuCopy8(data, block, len);
}
