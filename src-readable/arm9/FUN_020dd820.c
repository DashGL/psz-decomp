// FUN_020dd820 - readable. matched: src/arm9/FUN_020dd820.c
/* Return the 64-bit friend key from a DWC friend record if its type is friend-key (2), else 0. */
#include "psz_upper_v3.h"

u64 DwcAcc_GetFriendKey(const DwcAccFriendData *record)
{
    if (DwcAcc_GetFriendType(record) == DWC_ACC_TYPE_FRIEND_KEY)
        return DwcAcc_GetFriendKeyRaw(record);
    return 0;
}
