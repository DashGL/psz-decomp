// FUN_020dd2e0 - readable. matched: src/arm9/FUN_020dd2e0.c
/* Update the 2-bit friend-data type field in a DWC account record while preserving other flags. */
#include "psz_upper_v3.h"

void DwcAcc_SetFriendType(DwcAccFriendData *record, u32 friend_type)
{
    u32 cur_flags = DwcAcc_GetFlags(record);
    cur_flags &= ~DWC_ACC_TYPE_MASK;
    cur_flags |= friend_type;
    DwcAcc_SetFlags(record, cur_flags);
}
