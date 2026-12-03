// FUN_020014f4 - readable. matched: src/arm9/FUN_020014f4.c
/* Copy length bytes between potentially overlapping memory regions (memmove). */
#include <psz_sdk_arm_v3.h>

void *MSL_MemMove(void *dst, const void *src, u32 length)
{
    if (src >= dst) {
        const char *read_ptr = SDK_V3_CCHAR_PTR(src);
        char *write_ptr = SDK_V3_CHAR_PTR(dst);
        while (length) {
            *write_ptr++ = *read_ptr++;
            --length;
        }
    } else {
        const char *read_ptr = SDK_V3_CCHAR_PTR(src) + length;
        char *write_ptr = SDK_V3_CHAR_PTR(dst) + length;
        while (length) {
            *--write_ptr = *--read_ptr;
            --length;
        }
    }
    return dst;
}
