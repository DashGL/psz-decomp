// FUN_020e1534 - readable. matched: src/arm9/FUN_020e1534.c
/* Return the current DWC main state, or 0 if uninitialized. */
#include "psz_upper_v4.h"

u32 DwcMain_GetState(void)
{
    DwcMainWork *work = g_DwcMainGlobals.ctrl;
    if (work)
        return work->state;
    return 0;
}
