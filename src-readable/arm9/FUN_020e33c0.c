// FUN_020e33c0 - readable. matched: src/arm9/FUN_020e33c0.c
/* Return the state flag word at offset +0x20 of the active DWC match work block. */
#include "psz_upper_v1.h"

u32 DwcMatch_GetStateFlag(void)
{
    return g_DwcGlobalStatePtrs[3]->state_flag;
}
