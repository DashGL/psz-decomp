// FUN_020e33d8 - readable. matched: src/arm9/FUN_020e33d8.c
/* Disable the global DWC match active flag in DWC state slot 4. */
#include "psz_upper_v1.h"

void DwcMatch_DisableFlag(void)
{
    g_DwcGlobalState[4] = 0;
}
