// FUN_020dd334 - readable. matched: src/arm9/FUN_020dd334.c
/* Set or clear the login status flag bit (bit 3) on a DWC account record. */
#include "psz_upper_v3.h"

u32 DwcAcc_SetLoginFlag(DwcAccFriendData *record, u32 enabled)
{
    u32 cur_flags;
    if (enabled)
        cur_flags = DwcAcc_GetFlags(record) | DWC_ACC_FLAG_LOGIN;
    else
        cur_flags = DwcAcc_GetFlags(record) & ~DWC_ACC_FLAG_LOGIN;
    return DwcAcc_SetFlags(record, cur_flags);
}
