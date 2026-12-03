// FUN_020e4f54 - readable. matched: src/arm9/FUN_020e4f54.c
/* Return the connected client-side peer count from the matchmaking control block. */
#include "psz_upper_v4.h"

u32 DwcMatch_GetClientCount(void)
{
    if (Upper4_DwcMatch_GetCtrl())
        return Upper4_DwcMatch_GetCtrl()->client_count;
    return 0;
}
