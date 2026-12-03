// FUN_020dd83c - readable. matched: src/arm9/FUN_020dd83c.c
/* Extract the GameSpy profile ID from a friend record based on its stored friend type. */
#include "psz_upper_v5.h"

u32 DwcAcc_GetFriendPid(const DwcAccUserData *user_data, const DwcAccFriendData *record)
{
    switch (DwcAcc_GetFriendType(record)) {
    case DWC_ACC_FRIEND_TYPE_KEY:
        return DwcAcc_ExtractFriendKeyPid(DwcAcc_GetFriendKeyRaw(record), user_data->gamecode);
    case DWC_ACC_FRIEND_TYPE_GS:
        return DwcAcc_GetGsProfileId(record);
    case DWC_ACC_FRIEND_TYPE_EMPTY:
        return ~0u;
    default:
        return 0;
    }
}
