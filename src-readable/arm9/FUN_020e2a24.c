// FUN_020e2a24 - readable. matched: src/arm9/FUN_020e2a24.c
/* Look up the matching account index for a friend list slot, returning 0 if not found. */
#include "psz_upper_v4.h"

s32 DwcFriend_FindFriendIndex(s32 friend_index)
{
    DwcFriendData *friend_list = g_DwcFriendGlobalsAlt.ctrl->friend_list;
    s32 found_index;
    if (!friend_list)
        return 0;
    found_index = Upper4_DwcAcc_FindFriend(DwcLogin_GetUserData(), &friend_list[friend_index]);
    if (found_index)
        if (found_index != -1)
            return found_index;
    return 0;
}
