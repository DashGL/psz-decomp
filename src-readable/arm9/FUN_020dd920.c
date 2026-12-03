// FUN_020dd920 - readable. matched: src/arm9/FUN_020dd920.c
/* Compare two DWC friend records for equality according to their stored identifier type. */
#include "psz_upper_v9.h"

s32 DwcAcc_CompareFriendData(const void *lhs, const void *rhs)
{
    s32 data_type = DwcAcc_GetFriendDataType(lhs);
    if (data_type != DwcAcc_GetFriendDataType(rhs))
        return 0;
    if (data_type == DWC_ACC_FRIEND_TYPE_PROFILE) {
        s32 profile_id = DwcAcc_GetGsProfileId(lhs);
        if (profile_id == DwcAcc_GetGsProfileId(rhs))
            return 1;
        return 0;
    }
    if (data_type == DWC_ACC_FRIEND_TYPE_LOGIN) {
        u64 user_id = DwcAcc_GetUserId(lhs);
        if (user_id == DwcAcc_GetUserId(rhs)) {
            u32 password = DwcAcc_GetPassword(lhs);
            if (password == DwcAcc_GetPassword(rhs))
                return 1;
        }
        return 0;
    }
    if (data_type == DWC_ACC_FRIEND_TYPE_KEY) {
        u64 friend_key = DwcAcc_GetFriendKey(lhs);
        if (friend_key == DwcAcc_GetFriendKey(rhs))
            return 1;
        return 0;
    }
    return 0;
}
