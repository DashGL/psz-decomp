// FUN_020dd224 - readable. matched: src/arm9/FUN_020dd224.c
/* Store the high 32-bit payload word of a DWC account data record. */
#include "psz_upper_v1.h"

void DwcAcc_SetDataHigh(DwcAccData *acc, s32 high)
{
    acc->high = high;
}
