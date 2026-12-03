// FUN_020dd1f4 - readable. matched: src/arm9/FUN_020dd1f4.c
/* Return the high 32-bit payload word of a DWC account data record. */
#include "psz_upper_v1.h"

s32 DwcAcc_GetDataHigh(DwcAccData *acc)
{
    return acc->high;
}
