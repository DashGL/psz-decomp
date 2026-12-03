// FUN_020e2b78 - readable. matched: src/arm9/FUN_020e2b78.c
/* Clear the active DWC login/match work pointer in global DWC state. */
#include "psz_upper_v1.h"

void DwcLogin_ClearWorkPtr(void)
{
    g_DwcGlobalState[3] = 0;
}
