// FUN_020e33cc - readable. matched: src/arm9/FUN_020e33cc.c
/* Enable the global DWC match active flag in DWC state slot 4. */
#include "psz_upper_v1.h"

void DwcMatch_EnableFlag(void)
{
    g_DwcGlobalState[4] = 1;
}
