// FUN_020e0a0c - readable. matched: src/arm9/FUN_020e0a0c.c
/* Return 1 if the DWC Internet control state is in the fatal error state. */
#include "psz_upper_v4.h"

s32 DwcInet_IsFatalError(void)
{
    DwcInetWork *work = g_DwcInetGlobals.ctrl;
    if (work && work->state == DWC_INET_STATE_FATAL)
        return 1;
    return 0;
}
