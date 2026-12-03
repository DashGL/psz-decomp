// FUN_020dd6c4 - readable. matched: src/arm9/FUN_020dd6c4.c
/* Return non-zero if a DWC friend data record has a non-empty type code. */
#include "psz_upper_v3.h"

u32 DwcAcc_IsFriendDataValid(const DwcAccFriendData *record)
{
    return DwcAcc_GetFriendType(record) != DWC_ACC_TYPE_NONE;
}
