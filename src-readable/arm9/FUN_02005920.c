// FUN_02005920 - readable. matched: src/arm9/FUN_02005920.c
/* Return the length of a NUL-terminated 16-bit wide string (wcslen). */
#include <psz_sdk_arm_v3.h>

s32 MSL_WideStrLen(u16 *str)
{
    u32 count = ~0u;
    u16 ch;

    do {
        ch = *str++;
        count++;
    } while (ch);
    return SDK_V3_S32(count);
}
