// FUN_0202c6e8 - readable. matched: src/arm9/FUN_0202c6e8.c
/* Stream input bytes into a SHA-1 context, compressing each full 64-byte block. */
#include "psz_nns_arm_v4.h"

void CPSi_Sha1Update(CpsSha1Ctx4 *ctx, const u8 *input_data, u32 byte_len)
{
    u32 offset;
    u32 buf_pos = (ctx->count_lo >> 3) & CPS_SHA1_BLOCK_MASK;
    u32 fill_len;

    if ((ctx->count_lo += byte_len << 3) < (byte_len << 3))
        ctx->count_hi++;
    ctx->count_hi += byte_len >> 29;
    fill_len = CPS_SHA1_BLOCK_BYTES - buf_pos;
    if (byte_len >= fill_len) {
        MI_CpuCopy8(input_data, ctx->buf + buf_pos, fill_len);
        buf_pos = 0;
        CPSi_Sha1Transform4(ctx, ctx->buf);
        for (offset = fill_len; offset + CPS_SHA1_BLOCK_MASK < byte_len; offset += CPS_SHA1_BLOCK_BYTES)
            CPSi_Sha1Transform4(ctx, input_data + offset);
    } else
        offset = 0;
    MI_CpuCopy8(input_data + offset, ctx->buf + buf_pos, byte_len - offset);
}
