// FUN_020e1480 - readable. matched: src/arm9/FUN_020e1480.c
/* Return the total host count in the active DWC mesh session. */
#include "psz_upper_v4.h"

u32 DwcMain_GetNumHost(void)
{
    DwcMainWork *work = g_DwcMainGlobals.ctrl;
    if (!work)
        return 0;
    if (work->match_mode == DWC_MATCH_MODE_SERVER_A || work->match_mode == DWC_MATCH_MODE_SERVER_B)
        return DwcMatch_GetClientCount() + 1;
    return DwcMatch_GetHostCount() + 1;
}
