// FUN_0202be1c - readable. matched: src/arm9/FUN_0202be1c.c
/* Stream input bytes into an MD5 context, compressing each full 64-byte block. */
#include "psz_nns_arm_v4.h"

void CPSi_Md5Update(CpsMd5Ctx4 *ctx, const u8 *input_data, u32 byte_len)
{
    u32 offset;
    u32 buf_pos = (ctx->count[0] >> 3) & CPS_MD5_BLOCK_MASK;
    u32 fill_len;

    if ((ctx->count[0] += (byte_len << 3)) < (byte_len << 3))
        ctx->count[1]++;
    ctx->count[1] += (byte_len >> 29);
    fill_len = CPS_MD5_BLOCK_BYTES - buf_pos;

    if (byte_len >= fill_len) {
        MI_CpuCopy8(input_data, &ctx->buf[buf_pos], fill_len);
        buf_pos = 0;
        CPSi_Md5Transform(ctx->state, ctx->buf);
        for (offset = fill_len; offset + CPS_MD5_BLOCK_MASK < byte_len; offset += CPS_MD5_BLOCK_BYTES)
            CPSi_Md5Transform(ctx->state, &input_data[offset]);
    } else
        offset = 0;
    MI_CpuCopy8(&input_data[offset], &ctx->buf[buf_pos], byte_len - offset);
}
