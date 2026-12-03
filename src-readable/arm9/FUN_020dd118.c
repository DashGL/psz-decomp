// FUN_020dd118 - readable. matched: src/arm9/FUN_020dd118.c
/* Advance the global DWC authentication controller state to step 2. */
#include "psz_upper_v1.h"

void DwcAuth_SetStateStep2(void)
{
    g_DwcAuthCtrl[2] = DWC_AUTH_STATE_STEP2;
}
