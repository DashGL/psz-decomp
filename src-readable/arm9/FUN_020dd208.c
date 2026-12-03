// FUN_020dd208 - readable. matched: src/arm9/FUN_020dd208.c
/* Return the low 32-bit payload word of a DWC account data record. */
#include "psz_upper_v1.h"

s32 DwcAcc_GetDataLow(DwcAccData *acc)
{
    return acc->low;
}
