// FUN_020dd3fc - readable. matched: src/arm9/FUN_020dd3fc.c
/* Verify a 64-bit friend key's CRC against the gamecode stored in DWC user data. */
#include "psz_upper_v3.h"

u32 DwcAcc_CheckFriendKeyCrc(const DwcUserData *userdata, u32 key_low, u32 key_high)
{
    return DwcAcc_VerifyFriendKeyCrc(key_low, key_high, userdata->gamecode, 1);
}
