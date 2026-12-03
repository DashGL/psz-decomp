// FUN_02003728 - readable. matched: src/arm9/FUN_02003728.c
/* Copy up to the remaining capacity into a bounded string output context for snprintf. */
#include <psz_sdk_arm_v3.h>

s32 MSL_StringBufWrite(MslOutStringCtx *ctx, const char *src, u32 count)
{
    u32 pos = ctx->written;

    if (pos + count > ctx->max_len)
        count = ctx->max_len - pos;
    MSL_MemCopy(ctx->buffer + pos, src, count);
    ctx->written += count;
    return 1;
}
