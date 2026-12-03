// FUN_020db634 - readable. matched: src/arm9/FUN_020db634.c
/* Map the lower 2-bit WEP mode field in DWC AC work to its hardware flag word (0x30000 or 0x20000). */
#include "psz_upper_v3.h"

u32 DwcAc_GetWepFlagA(DwcAcWepWorkA *work)
{
    if (work->mode_low == 1)
        return DWC_AC_WEP_FLAG_A_ON;
    return DWC_AC_WEP_FLAG_A_OFF;
}
