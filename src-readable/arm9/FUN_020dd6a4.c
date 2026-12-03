// FUN_020dd6a4 - readable. matched: src/arm9/FUN_020dd6a4.c
/* Return non-zero if a DWC account record holds a valid login ID (type 1). */
#include "psz_upper_v3.h"

u32 DwcAcc_IsLoginIdValid(const DwcAccFriendData *record)
{
    return DwcAcc_GetFriendType(record) == DWC_ACC_TYPE_LOGIN_ID;
}
