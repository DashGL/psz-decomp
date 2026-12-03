// FUN_020dd410 - readable. matched: src/arm9/FUN_020dd410.c
/* Verify that a 64-bit friend key's checksum matches its embedded profile ID and gamecode. */
#include "psz_upper_v5.h"

s32 DwcAcc_VerifyFriendKeyCrc(u64 friend_key, u32 gamecode, u32 method)
{
    s32 profile_id = UPPER5_LO32_S32(friend_key);
    if (profile_id <= 0)
        return 0;
    if (DwcAcc_BuildFriendKey(profile_id, gamecode, method) == friend_key)
        return 1;
    return 0;
}
