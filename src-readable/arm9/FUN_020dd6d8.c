// FUN_020dd6d8 - readable. matched: src/arm9/FUN_020dd6d8.c
/* Verify whether a DWC friend key record has a valid checksum and format. */
#include "psz_upper_v1.h"

u32 DwcAcc_CheckFriendKey(void *friend_key)
{
    return DwcAcc_IsValidFriendKey(friend_key);
}
