// FUN_020e16f8 - readable. matched: src/arm9/FUN_020e16f8.c
/* Reset this console's AID field in the DWC main control block to 0. */
#include "psz_upper_v4.h"

void DwcMain_ClearOwnAid(void)
{
    g_DwcMainGlobals.ctrl->own_aid = 0;
}
