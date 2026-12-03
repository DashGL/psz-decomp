// FUN_020dd910 - readable. matched: src/arm9/FUN_020dd910.c
/* Encode a friend key using the game code stored in the DWC user data block. */
#include "psz_upper_v1.h"

u32 DwcAcc_EncodeUserFriendKey(const DwcUserData *userdata, u32 record, u32 output)
{
    return DwcAcc_EncodeFriendKey(record, userdata->gamecode, output);
}
