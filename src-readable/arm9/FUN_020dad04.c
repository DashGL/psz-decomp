// FUN_020dad04 - readable. matched: src/arm9/FUN_020dad04.c
/* Return the current DWC auto-connect status byte, or 0 if the status block is unallocated. */
#include "psz_upper_v3.h"

u32 DwcAc_GetStatus(void)
{
    DwcAcStatusInfo *info = g_DwcAcStateTable[3];
    return info ? info->status : 0;
}
