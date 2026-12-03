// FUN_020e2a58 - readable. matched: src/arm9/FUN_020e2a58.c
/* Search the registered friend list for the index matching a profile ID. */
#include "psz_upper_v6.h"

s32 DwcFriend_FindByProfileId(s32 profile_id)
{
    s32 friend_idx;
    if (g_DwcFriendGlobalsAlt.ctrl == 0 || profile_id == 0)
        return -1;
    for (friend_idx = 0; friend_idx < g_DwcFriendGlobalsAlt.ctrl->friend_list_len; friend_idx++) {
        if (profile_id == Upper6_DwcFriend_GetProfileId(friend_idx))
            return friend_idx;
    }
    return -1;
}
