// FUN_020dd37c - readable. matched: src/arm9/FUN_020dd37c.c
/* Set or clear the buddy status flag bit (bit 5) on a DWC account record. */
#include "psz_upper_v3.h"

u32 DwcAcc_SetBuddyFlag(DwcAccFriendData *record, u32 enabled)
{
    u32 cur_flags;
    if (enabled)
        cur_flags = DwcAcc_GetFlags(record) | DWC_ACC_FLAG_BUDDY;
    else
        cur_flags = DwcAcc_GetFlags(record) & ~DWC_ACC_FLAG_BUDDY;
    return DwcAcc_SetFlags(record, cur_flags);
}
