// FUN_02003dd4 - readable. matched: src/arm9/FUN_02003dd4.c
/* Append up to count characters from src to dst and NUL-terminate the result (strncat). */
#include <psz_sdk_arm_v3.h>

s8 *MSL_StrNCat(s8 *dst, const s8 *src, u32 count)
{
    s8 *cursor = dst;

    MSL_SKIP_TO_NUL(cursor);
    while (count) {
        if (MSL_VOL_STORE_SCHAR(cursor++, *src++) == 0) {
            cursor--;
            break;
        }
        count--;
    }
    *cursor = 0;
    return dst;
}
