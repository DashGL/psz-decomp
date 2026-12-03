// FUN_02064b4c - readable. matched: src/arm9/FUN_02064b4c.c
/* Decode an MB cache packet header (types 7, 8, or 9) into dst and advance the input stream cursor. */
#include "psz_arm_tail_v1.h"

u8 *MBi_DecodeCacheEntry(u8 *src, u8 *dst, u8 *cursor)
{
    switch (*dst = *src) {
    case MB_CACHE_CMD_BLOCK:
        if (MBi_CheckCachePageReady(cursor))
            return AT1_U8_PTR(g_MbCacheWork.page_table_base + ((AT1_INT(cursor) - 1) << 5));
        dst[2] = src[1];
        if (AT1_INT(dst[2]) > g_MbCacheWork.max_page_index)
            return 0;
        AT1_MI_CpuCopy8(src + 2, dst + 3, g_MbCacheWork.payload_size);
        cursor = MBi_CommitCacheEntry(dst, cursor);
        break;
    case MB_CACHE_CMD_HEADER_ONLY:
        cursor = src + 3;
        *AT1_U16_PTR(dst + 2) = src[1];
        *AT1_U16_PTR(dst + 2) |= (src[2] << 8) & 0xff00;
        break;
    case MB_CACHE_CMD_HEADER_DATA:
        cursor = src + 3;
        *AT1_U16_PTR(dst + 2) = src[1];
        *AT1_U16_PTR(dst + 2) |= (src[2] << 8) & 0xff00;
        AT1_MI_CpuCopy8(cursor, dst + 4, g_MbCacheWork.payload_size);
        cursor += g_MbCacheWork.payload_size;
        break;
    default:
        return 0;
    }
    return cursor;
}
