// FUN_020e14b4 - readable. matched: src/arm9/FUN_020e14b4.c
/* Return this console's AID from the DWC main control block, or 0 if uninitialized. */
#include "psz_upper_v4.h"

u32 DwcMain_GetOwnAid(void)
{
    DwcMainWork *work = g_DwcMainGlobals.ctrl;
    if (work)
        return work->own_aid;
    return 0;
}
