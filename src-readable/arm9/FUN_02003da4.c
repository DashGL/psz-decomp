// FUN_02003da4 - readable. matched: src/arm9/FUN_02003da4.c
/* Append a NUL-terminated source string to the end of a destination string (strcat). */
#include <psz_sdk_arm_v3.h>

s8 *MSL_StrCat(s8 *dst, const s8 *src)
{
    s8 *cursor = dst;

    MSL_SKIP_TO_NUL(cursor);
    MSL_COPY_STR_LOOP(cursor, src);
    return dst;
}
