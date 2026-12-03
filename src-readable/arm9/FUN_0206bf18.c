// FUN_0206bf18 - readable. matched: src/arm9/FUN_0206bf18.c
/* Copy a NUL-terminated string up to buf_size-1 bytes, always NUL-terminating, returning strlen(src). */
#include "psz_nitro_arm_v3.h"

u32 STD_CopyLString(s8 *dst_buf, const s8 *src_str, s32 buf_size)
{
    s32 idx;
    const s8 *cursor = src_str;

    for (idx = 0; idx < buf_size - 1; idx++) {
        dst_buf[idx] = *cursor;
        if (!*cursor)
            break;
        cursor++;
    }
    if (idx >= buf_size - 1 && buf_size)
        dst_buf[idx] = 0;
    return STD_GetStringLength(src_str);
}
