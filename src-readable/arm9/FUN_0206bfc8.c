// FUN_0206bfc8 - readable. matched: src/arm9/FUN_0206bfc8.c
/* Return 1 if ch is an ASCII whitespace character (TAB..CR or SPACE), else 0. */
#include "psz_nitro_arm_v3.h"

s32 STD_IsSpace(u32 ch)
{
    u32 offset = ch - STD_ISSPACE_BASE_CHAR;
    s32 is_ws = 0;
    if (offset > STD_ISSPACE_MAX_SPAN)
        return 0;
    if (STD_ISSPACE_BITMASK & (1u << offset))
        is_ws = 1;
    return is_ws;
}
