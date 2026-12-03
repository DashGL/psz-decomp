// FUN_020dc92c - readable. matched: src/arm9/FUN_020dc92c.c
/* Decode a Base64-encoded byte sequence into output up to capacity and return the decoded byte length. */
#include "psz_upper_v9.h"

u32 DwcAc_Base64Decode(const u8 *src, u8 *dst, u32 src_len, u32 dst_cap)
{
    s32 tail_len;
    s32 aligned_len;
    if (dst_cap >= ((src_len * 3u) >> 2)) {
        tail_len = src_len & 3;
        aligned_len = src_len - tail_len;
    } else
        return DWC_AC_B64_INVALID;
    {
        s32 offset;
        s32 idx;
        for (offset = 0; offset < aligned_len; offset += 4) {
            u32 packed;
            u32 bits = 0;
            for (idx = 0; idx < 4; idx++)
                bits |= DwcAc_Base64DecodeChar(src[offset + idx]) << ((3 - idx) * 6);
            packed = bits;
            for (idx = 0; idx < 3; idx++)
                dst[(offset / 4) * 3 + idx] = UPPER9_U32_BYTE_AT(packed, 2 - idx);
        }
        if (tail_len) {
            u32 tail_packed = 0;
            u32 tail_bits = 0;
            for (idx = 0; idx < tail_len; idx++) {
                tail_bits |= DwcAc_Base64DecodeChar(src[aligned_len + idx]) << ((3 - idx) * 6);
                tail_packed |= tail_bits;
            }
            for (idx = 0; idx < tail_len; idx++)
                dst[(aligned_len * 3) / 4 + idx] = UPPER9_U32_BYTE_AT(tail_packed, 2 - idx);
        }
    }
    return (src_len * 3u) >> 2;
}
