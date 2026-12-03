// FUN_020e6b74 - readable. matched: src/arm9/FUN_020e6b74.c
/* Dispatch a matchmaking suspend request based on whether matching is idle or active. */
#include "psz_upper_v4.h"

void DwcMatch_DispatchSuspend(u32 flag)
{
    if (!Upper4_DwcMatch_GetCtrl()->match_state)
        Upper4_DwcMatch_SuspendIdle(flag);
    else
        Upper4_DwcMatch_SuspendActive(flag);
}
