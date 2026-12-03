// FUN_020e83f0 - readable. matched: src/arm9/FUN_020e83f0.c
/* Return whether a profile ID matches any entry in the match friend index list. */
#include "psz_upper_v6.h"

s32 DwcMatch_HasFriendProfileId(s32 profile_id)
{
    s32 list_idx;
    if (Upper6_DwcMatch_GetCtrl()->friend_list_ptr == 0)
        return 0;
    for (list_idx = 0; list_idx < Upper6_DwcMatch_GetCtrl()->friend_index_count; list_idx++) {
        s32 friend_pid = Upper6_DwcFriend_GetProfileId(
            Upper6_DwcMatch_GetCtrl()->friend_indices[list_idx]);
        if (friend_pid > 0 && friend_pid == profile_id)
            return 1;
    }
    return 0;
}
