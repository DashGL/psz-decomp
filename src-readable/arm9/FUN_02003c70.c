// FUN_02003c70 - readable. matched: src/arm9/FUN_02003c70.c
/* Return the length of a NUL-terminated byte string (strlen). */
#include <psz_sdk_arm_v3.h>

u32 MSL_StrLen(const s8 *str)
{
    u32 count = ~0u;

    do { count++; } while (*str++);
    return count;
}
