// FUN_02003f6c - readable. matched: src/arm9/FUN_02003f6c.c
/* Locate the first occurrence of byte ch (including NUL) in a C string (strchr). */
#include <psz_sdk_arm_v3.h>

s8 *MSL_StrChr(const s8 *str, s32 ch)
{
    s8 target = SDK_V3_S8(ch);
    s8 cur = *str++;

    while (cur) {
        if (cur == target)
            return SDK_V3_SCHAR_PTR(str - 1);
        cur = *str++;
    }
    if (target)
        return 0;
    return SDK_V3_SCHAR_PTR(str - 1);
}
