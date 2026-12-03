// FUN_020dd228 - readable. matched: src/arm9/FUN_020dd228.c
/* Store both the low and high 32-bit payload words of a DWC account data record. */
#include "psz_upper_v1.h"

void DwcAcc_SetDataPair(DwcAccData *acc, u32 low, u32 high)
{
    acc->low = low;
    acc->high = high;
}
