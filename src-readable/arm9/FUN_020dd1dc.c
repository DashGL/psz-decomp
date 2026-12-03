// FUN_020dd1dc - readable. matched: src/arm9/FUN_020dd1dc.c
/* Extract the 43-bit DWC user ID from an account record's header and low word. */
#include "psz_upper_v3.h"

u64 DwcAcc_GetUserId(const DwcAccFriendData *record)
{
    return (UPPER_TO_U64(record->id_header & DWC_ACC_USERID_HI_MASK) << 32) | record->low;
}
