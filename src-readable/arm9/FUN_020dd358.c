// FUN_020dd358 - readable. matched: src/arm9/FUN_020dd358.c
/* Set or clear the sync status flag bit (bit 4) on a DWC account record. */
#include "psz_upper_v3.h"

u32 DwcAcc_SetSyncFlag(DwcAccFriendData *record, u32 enabled)
{
    u32 cur_flags;
    if (enabled)
        cur_flags = DwcAcc_GetFlags(record) | DWC_ACC_FLAG_SYNC;
    else
        cur_flags = DwcAcc_GetFlags(record) & ~DWC_ACC_FLAG_SYNC;
    return DwcAcc_SetFlags(record, cur_flags);
}
