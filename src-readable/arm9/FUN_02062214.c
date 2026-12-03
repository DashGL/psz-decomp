// FUN_02062214 - readable. matched: src/arm9/FUN_02062214.c
/* Return the number of UTF-16 code units before the terminating NUL halfword. */
#include "psz_nitro_arm_v3.h"

u32 MBi_StrLen16(const u16 *wide_str)
{
    u32 count = 0;
    while (*wide_str++)
        count++;
    return count;
}
