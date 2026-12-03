// FUN_020dd2b0 - readable. matched: src/arm9/FUN_020dd2b0.c
/* Return non-zero if the buddy status flag bit (bit 5) is set on a DWC account record. */
#include "psz_upper_v3.h"

u32 DwcAcc_IsBuddyFlagSet(const DwcAccFriendData *record)
{
    return (DwcAcc_GetFlags(record) & DWC_ACC_FLAG_BUDDY) == DWC_ACC_FLAG_BUDDY;
}
