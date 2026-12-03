// FUN_020dd31c - readable. matched: src/arm9/FUN_020dd31c.c
/* Clear all status flag bits (bits 2..5) on a DWC account record. */
#include "psz_upper_v3.h"

u32 DwcAcc_ClearStatusFlags(DwcAccFriendData *record)
{
    u32 cur_flags = DwcAcc_GetFlags(record);
    return DwcAcc_SetFlags(record, cur_flags & ~DWC_ACC_FLAG_STATUS_MASK);
}
