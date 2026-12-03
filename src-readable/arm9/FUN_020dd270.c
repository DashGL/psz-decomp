// FUN_020dd270 - readable. matched: src/arm9/FUN_020dd270.c
/* Return 1 if a friend record holds a GameSpy profile ID with its valid bit set. */
#include "psz_upper_v5.h"

u32 DwcAcc_IsValidProfileBits(const DwcAccFriendData *record)
{
    if (DwcAcc_GetFriendType(record) == DWC_ACC_FRIEND_TYPE_GS)
        return (DwcAcc_GetFlags(record) & DWC_ACC_PROFILE_BIT_VALID) == DWC_ACC_PROFILE_BIT_VALID;
    return 0;
}
