// FUN_02003c8c - readable. matched: src/arm9/FUN_02003c8c.c
/* Copy a NUL-terminated C string using word-at-a-time NUL detection when src and dst share alignment (strcpy). */
#include "psz_sdk_arm_v4.h"

char *MSL_StrCpy(char *dst_str, const char *src_str)
{
    const u8 *src_ptr = SDK_V4_CU8_PTR(src_str);
    u8 *dst_ptr = SDK_V4_U8_PTR(dst_str);
    u32 align_rem = SDK_V4_U32(src_ptr) & 3u;
    u32 cur_byte;

    if ((SDK_V4_U32(dst_ptr) & 3u) == align_rem) {
        if (align_rem) {
            cur_byte = *src_ptr;
            *dst_ptr = SDK_V4_U8(cur_byte);
            if (!cur_byte)
                return dst_str;
            align_rem = 3 - align_rem;
            while (align_rem) {
                cur_byte = *++src_ptr;
                *++dst_ptr = SDK_V4_U8(cur_byte);
                if (!cur_byte)
                    return dst_str;
                --align_rem;
            }
            ++dst_ptr;
            ++src_ptr;
        }
        {
            const u32 *word_src = SDK_V4_CU32_PTR(src_ptr);
            u32 *word_dst = SDK_V4_U32_PTR(dst_ptr);
            u32 word_val = *word_src;
            u32 nul_test = (word_val + MSL_V4_STRCPY_LO_MASK) & ~word_val;

            if (!(nul_test & MSL_V4_STRCPY_HI_MASK)) {
                --word_dst;
                do {
                    *++word_dst = word_val;
                    word_val = *++word_src;
                    nul_test = word_val + MSL_V4_STRCPY_LO_MASK;
                    nul_test = nul_test & ~word_val;
                } while (!(nul_test & MSL_V4_STRCPY_HI_MASK));
                ++word_dst;
            }
            dst_ptr = SDK_V4_U8_PTR(word_dst);
            src_ptr = SDK_V4_CU8_PTR(word_src);
        }
    }
    cur_byte = *src_ptr;
    *dst_ptr = SDK_V4_U8(cur_byte);
    if (cur_byte) {
        do {
            cur_byte = *++src_ptr;
            *++dst_ptr = SDK_V4_U8(cur_byte);
        } while (cur_byte);
    }
    return dst_str;
}
