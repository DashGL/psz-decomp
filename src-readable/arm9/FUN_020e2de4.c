// FUN_020e2de4 - readable. matched: src/arm9/FUN_020e2de4.c
/* Remove a duplicate friend entry matching tail_idx's profile ID and flag list_changed. */
#include "psz_upper_v6.h"

s32 DwcFriend_DeduplicateTailEntry(DwcFriendData *friend_list, s32 tail_idx, s32 target_pid)
{
    s32 scan_idx;
    for (scan_idx = 0; scan_idx < tail_idx; scan_idx++) {
        s32 existing_pid = Upper6_DwcFriend_GetProfileId(scan_idx);
        if (existing_pid && existing_pid == target_pid) {
            if (Upper6_DwcAcc_IsBuddyValid(&friend_list[tail_idx])
                && Upper6_DwcAcc_IsBuddyValid(&friend_list[scan_idx]) == 0)
                Upper6_DwcFriend_DeleteAndSwap(friend_list, scan_idx, tail_idx);
            else
                Upper6_DwcFriend_DeleteAndSwap(friend_list, tail_idx, scan_idx);
            g_DwcFriendGlobals.ctrl->list_changed = 1;
            return 1;
        }
    }
    return 0;
}
