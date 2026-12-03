// FUN_020dd148 - readable. matched: src/arm9/FUN_020dd148.c
/* Advance the global DWC authentication controller state to step 11. */
#include "psz_upper_v1.h"

void DwcAuth_SetStateStep11(void)
{
    g_DwcAuthCtrl[2] = DWC_AUTH_STATE_STEP11;
}
