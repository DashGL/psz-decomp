// FUN_020dd878 - readable. matched: src/arm9/FUN_020dd878.c
/* Generate a 64-bit DWC friend key from the user data's GameSpy profile ID and gamecode. */
#include "psz_upper_v3.h"

u64 DwcAcc_CreateFriendKey(const DwcUserData *userdata)
{
    u64 friend_key = 0;
    if (userdata->gs_profile_id)
        friend_key = DwcAcc_BuildFriendKey(userdata->gs_profile_id, userdata->gamecode, 1);
    return friend_key;
}
