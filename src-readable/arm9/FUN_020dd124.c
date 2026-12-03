// FUN_020dd124 - readable. matched: src/arm9/FUN_020dd124.c
/* Advance the global DWC authentication controller state to step 4. */
#include "psz_upper_v1.h"

void DwcAuth_SetStateStep4(void)
{
    g_DwcAuthCtrl[2] = DWC_AUTH_STATE_STEP4;
}
