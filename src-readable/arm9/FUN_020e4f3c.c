// FUN_020e4f3c - readable. matched: src/arm9/FUN_020e4f3c.c
/* Return the connected host-side peer count from the matchmaking control block. */
#include "psz_upper_v4.h"

u32 DwcMatch_GetHostCount(void)
{
    if (Upper4_DwcMatch_GetCtrl())
        return Upper4_DwcMatch_GetCtrl()->host_count;
    return 0;
}
