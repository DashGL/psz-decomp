// FUN_020dd43c - readable. matched: src/arm9/FUN_020dd43c.c
/* Validate a 64-bit friend key across both checksum methods and return its profile ID. */
#include "psz_upper_v5.h"

s32 DwcAcc_ExtractFriendKeyPid(u64 friend_key, u32 gamecode)
{
    s32 key_method;
    for (key_method = 0; key_method < DWC_ACC_KEY_METHOD_COUNT; key_method++) {
        if (DwcAcc_VerifyFriendKeyCrc(friend_key, gamecode, key_method))
            return UPPER5_LO32_S32(friend_key);
    }
    return 0;
}
