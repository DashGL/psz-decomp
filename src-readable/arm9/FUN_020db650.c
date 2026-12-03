// FUN_020db650 - readable. matched: src/arm9/FUN_020db650.c
/* Map the middle 2-bit WEP mode field in DWC AC work to its hardware flag word (0xc0000 or 0x80000). */
#include "psz_upper_v3.h"

u32 DwcAc_GetWepFlagB(const DwcAcWepWorkB *work)
{
    if (work->mode_mid == 1)
        return DWC_AC_WEP_FLAG_B_ON;
    return DWC_AC_WEP_FLAG_B_OFF;
}
