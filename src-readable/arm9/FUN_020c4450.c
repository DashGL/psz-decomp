// FUN_020c4450 - readable. matched: src/arm9/FUN_020c4450.c
/* Copy a 2-byte header and 14-byte body from src into dst and return dst. */
#include "psz_upper_v2.h"

u8 *UpperTag_CopyRecord(u8 *restrict dst, u8 *restrict src)
{
    MI_CpuCopy8(src, dst, UPPER_TAG_HDR_LEN);
    MI_CpuCopy8(src + UPPER_TAG_HDR_LEN, dst + UPPER_TAG_HDR_LEN, UPPER_TAG_BODY_LEN);
    return dst;
}
