// FUN_020e2ff0 - readable. matched: src/arm9/FUN_020e2ff0.c
/* Handle GP profile-search results during friend sync: deduplicate, add buddy requests, or mark established friends synced. */
#include "psz_arm9_final_d.h"

void FdDwcFriend_OnProfileSearch(void *gp_conn, FdDwcGpProfileSearchArg *arg, int friend_idx)
{
    int buddy_idx, match_idx;

    if (arg->result == 0 && arg->num_matches && FdDwcAcc_GetFriendType(&FdDwcFriend_GlobalDat.cnt->friend_list[friend_idx])) {
        if (FdDwcFriend_GlobalDat.cnt->state != 1)
            return;
        for (match_idx = 0; match_idx < arg->num_matches; match_idx++) {
            if (FdDwcFriend_IsDuplicate(FdDwcFriend_GlobalDat.cnt->friend_list, friend_idx, arg->matches[match_idx].profile_id)) {
                FdDwcFriend_GlobalDat.cnt->sync_index++;
                FdDwcFriend_GlobalDat.cnt->sync_phase = 1;
                arg->more_flag = 0x601;
                return;
            }
        }
        for (match_idx = 0; match_idx < arg->num_matches; match_idx++) {
            FdDwcFriend_HandleGpResult(FdGp_GetBuddyIndex(gp_conn, arg->matches[match_idx].profile_id, &buddy_idx));
            if (buddy_idx == -1) {
                FdDwcFriend_SendBuddyRequest(arg->matches[match_idx].profile_id);
                FdDwcAcc_SetFriendPending(&FdDwcFriend_GlobalDat.cnt->friend_list[friend_idx], 1);
            } else {
                FdDwcAcc_SetFriendProfileId(&FdDwcFriend_GlobalDat.cnt->friend_list[friend_idx], arg->matches[0].profile_id);
                FdDwcAcc_SetFriendFlag(&FdDwcFriend_GlobalDat.cnt->friend_list[friend_idx]);
                FdDwcAcc_SetFriendSync(&FdDwcFriend_GlobalDat.cnt->friend_list[friend_idx], 1);
                FdDwcFriend_NotifySynced(friend_idx);
                FdDwcFriend_GlobalDat.cnt->sync_index++;
                FdDwcFriend_GlobalDat.cnt->sync_phase = 1;
                arg->more_flag = 0x601;
                FdDwcFriend_GlobalDat.cnt->list_changed = 1;
                return;
            }
        }
        if (arg->more_flag != 0x600) {
            FdDwcFriend_GlobalDat.cnt->sync_index++;
            FdDwcFriend_GlobalDat.cnt->sync_phase = 1;
        }
        return;
    }
    if (arg->result) {
        if (!FdDwcFriend_HandleGpResult(arg->result))
            return;
    } else {
        FdDwcFriendCnt *cnt = FdDwcFriend_GlobalDat.cnt;
        if (cnt->state == 1 || !FdDwcAcc_GetFriendType(&cnt->friend_list[friend_idx])) {
            FdDwcFriend_GlobalDat.cnt->sync_index++;
            FdDwcFriend_GlobalDat.cnt->sync_phase = 1;
        }
    }
}
