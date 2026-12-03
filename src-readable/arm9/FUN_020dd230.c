// FUN_020dd230 - readable. matched: src/arm9/FUN_020dd230.c
/* Store the low 32-bit payload word of a DWC account data record. */
#include "psz_upper_v1.h"

void DwcAcc_SetDataLow(DwcAccData *acc, s32 low)
{
    acc->low = low;
}
