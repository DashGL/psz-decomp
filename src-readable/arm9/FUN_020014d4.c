// FUN_020014d4 - readable. matched: src/arm9/FUN_020014d4.c
/* Copy count bytes from src to dst and return dst (memcpy). */
#include <psz_sdk_arm_v3.h>

void *MSL_MemCopy(void *dst, const void *src, u32 count)
{
    s8 *write_ptr = SDK_V3_SCHAR_PTR(dst);
    const s8 *read_ptr = SDK_V3_SCHAR_PTR(src);

    if (count) {
        do {
            *write_ptr++ = *read_ptr++;
        } while (--count);
    }
    return dst;
}
