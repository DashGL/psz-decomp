// FUN_020dd2c8 - readable. matched: src/arm9/FUN_020dd2c8.c
/* Check the validity flag of a DWC account record. */
#include "psz_upper_v1.h"

u32 DwcAcc_TestFlag(void *record)
{
    return DwcAcc_TestFlagInternal(record);
}
