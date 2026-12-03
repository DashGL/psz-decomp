// FUN_020015ec - readable. matched: src/arm9/FUN_020015ec.c
/* Fill a byte range with a repeated byte value using 32-byte unrolled word stores when >= 32 bytes. */
#include "psz_sdk_arm_v4.h"

void MSL_FillMem(u32 dst_addr, u32 fill_val, u32 byte_count)
{
    u32 pattern = fill_val & 0xffu;
    u32 align_bytes, loop_cnt;

    if (byte_count >= 32) {
        align_bytes = (0u - dst_addr) & 3u;
        if (align_bytes) {
            byte_count -= align_bytes;
            do {
                *SDK_V4_U8_PTR(dst_addr) = pattern;
                dst_addr++;
            } while (--align_bytes);
        }
        if (pattern)
            pattern |= ((pattern << 24) | (pattern << 16)) | (pattern << 8);
        loop_cnt = byte_count >> 5;
        if (loop_cnt) {
            do {
                SDK_V4_U32_PTR(dst_addr)[0] = pattern;
                SDK_V4_U32_PTR(dst_addr)[1] = pattern;
                SDK_V4_U32_PTR(dst_addr)[2] = pattern;
                SDK_V4_U32_PTR(dst_addr)[3] = pattern;
                SDK_V4_U32_PTR(dst_addr)[4] = pattern;
                SDK_V4_U32_PTR(dst_addr)[5] = pattern;
                SDK_V4_U32_PTR(dst_addr)[6] = pattern;
                SDK_V4_U32_PTR(dst_addr)[7] = pattern;
                dst_addr += 32;
            } while (--loop_cnt);
        }
        loop_cnt = (byte_count & 31) >> 2;
        if (loop_cnt) {
            do {
                *SDK_V4_U32_PTR(dst_addr) = pattern;
                dst_addr += 4;
            } while (--loop_cnt);
        }
        byte_count &= 3;
    }
    if (byte_count) {
        do {
            *SDK_V4_U8_PTR(dst_addr) = pattern;
            dst_addr++;
        } while (--byte_count);
    }
}
