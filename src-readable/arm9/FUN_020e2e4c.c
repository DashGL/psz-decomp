// FUN_020e2e4c - readable. matched: src/arm9/FUN_020e2e4c.c
/* Deduplicate entries with matching profile IDs in the friend list and return the index of target_pid. */
#include "psz_upper_v9.h"

s32 DwcFriend_DeduplicateList(DwcFriendSlot *friend_list, s32 list_len, u32 target_pid)
{
    s32 match_idx = -1;
    s32 outer;
    for (outer = 0; outer < list_len; outer++) {
        s32 pid = DwcFriend_GetProfileIdByIdx(outer);
        if (pid) {
            s32 inner;
            if (pid == UPPER9_TO_S32(target_pid))
                match_idx = outer;
            for (inner = outer + 1; inner < list_len; inner++) {
                if (pid == DwcFriend_GetProfileIdByIdx(inner)) {
                    if (DwcAcc_GetFriendFlag(UPPER9_FRIEND_BASE_AT(friend_list, outer)) == DWC_FRIEND_FLAG_KEY &&
                        DwcAcc_GetFriendFlag(&friend_list[inner]) == DWC_FRIEND_FLAG_PROFILE)
                        DwcAcc_SetFriendProfileId(&friend_list[outer], pid);
                    if (DwcAcc_IsBuddy(&friend_list[inner]))
                        DwcAcc_SetBuddyFlag(&friend_list[outer]);
                    DwcFriend_DeleteDuplicate(friend_list, inner, outer);
                    g_DwcFriendGlobal.ctrl->dirty = 1;
                }
            }
        }
    }
    return match_idx;
}
