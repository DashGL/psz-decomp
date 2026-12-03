// FUN_020dd244 - readable. matched: src/arm9/FUN_020dd244.c
/* Extract the 2-bit friend-data type code from a DWC account record's flag bits. */
#include "psz_upper_v3.h"

u32 DwcAcc_GetFriendType(const DwcAccFriendData *record)
{
    return DwcAcc_GetFlags(record) & DWC_ACC_TYPE_MASK;
}
