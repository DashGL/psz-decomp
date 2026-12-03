// FUN_020dd13c - readable. matched: src/arm9/FUN_020dd13c.c
/* Advance the global DWC authentication controller state to step 9. */
#include "psz_upper_v1.h"

void DwcAuth_SetStateStep9(void)
{
    g_DwcAuthCtrl[2] = DWC_AUTH_STATE_STEP9;
}
