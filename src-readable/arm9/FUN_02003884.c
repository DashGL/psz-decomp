// FUN_02003884 - readable. matched: src/arm9/FUN_02003884.c
/* Format a va_list into a bounded string buffer and NUL-terminate the output (vsnprintf). */
#include <psz_sdk_arm_v3.h>

u32 MSL_VSnPrintf(char *dst, u32 size, const char *fmt, MslVaList args)
{
    MslOutStringCtx ctx;
    u32 total_len;

    ctx.buffer = dst;
    ctx.max_len = size;
    ctx.written = 0;
    total_len = MSL_PFormatter(MSL_StringBufWrite, &ctx, fmt, args);
    if (!dst)
        return total_len;
    if (total_len < size) {
        dst[total_len] = 0;
        return total_len;
    }
    if (size)
        (dst + size)[-1] = 0;
    return total_len;
}
