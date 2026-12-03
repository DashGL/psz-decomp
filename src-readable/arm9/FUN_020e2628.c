// FUN_020e2628 - readable. matched: src/arm9/FUN_020e2628.c
/* Return 0 while friend buddy sync is in active states 1 or 2, else 1. */
#include "psz_upper_v4.h"

s32 DwcFriend_IsIdle(void)
{
    DwcFriendWork *work = g_DwcFriendGlobals.ctrl;
    if (work && UPPER4_TO_U8(work->buddy_state + 255) <= 1)
        return 0;
    return 1;
}
