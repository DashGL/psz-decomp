// FUN_020e2bfc - readable. matched: src/arm9/FUN_020e2bfc.c
/* Synchronize local friend roster against the GP server buddy list: prune removed buddies, request new ones, and search keys. */
#include "psz_arm9_final_d.h"

void FdDwcFriend_SyncBuddyList(FdDwcFriendKey *friend_list, int friend_count)
{
    int num_buddies, buddy_idx;
    char key_buf[0x18];
    int status_buf[0x85];
    FdDwcFriendCnt *cnt = FdDwcFriend_GlobalDat.cnt;

    if (cnt->sync_phase == 0) {
        FdDwcFriend_HandleGpResult(FdGp_GetNumBuddies(cnt->gp_conn, &num_buddies));
        for (buddy_idx = 0; buddy_idx < num_buddies; buddy_idx++) {
            int friend_idx;
            FdDwcFriend_HandleGpResult(FdGp_GetBuddyStatus(FdDwcFriend_GlobalDat.cnt->gp_conn, buddy_idx, status_buf));
            for (friend_idx = 0; friend_idx < friend_count; friend_idx++) {
                if (status_buf[0] == FdDwcFriend_GetProfileId(friend_idx)) {
                    if (!FdDwcAcc_IsValidFriend(&friend_list[friend_idx])) {
                        FdDwcAcc_SetFriendProfileId(&friend_list[friend_idx], status_buf[0]);
                        FdDwcAcc_SetFriendFlag(&friend_list[friend_idx]);
                        FdDwcFriend_GlobalDat.cnt->list_changed = 1;
                    }
                    break;
                }
            }
            if (friend_idx == friend_count) {
                FdDwcFriend_HandleGpResult(FdGp_DeleteBuddy(FdDwcFriend_GlobalDat.cnt->gp_conn, status_buf[0]));
                num_buddies--;
                buddy_idx--;
            }
        }
        FdDwcFriend_GlobalDat.cnt->sync_phase = 1;
    }
    while (FdDwcFriend_GlobalDat.cnt->sync_index < friend_count) {
        if (!FdDwcAcc_IsEmptyFriend(&friend_list[FdDwcFriend_GlobalDat.cnt->sync_index])) {
            int profile_id = FdDwcFriend_GetProfileId(FdDwcFriend_GlobalDat.cnt->sync_index);
            if (profile_id) {
                if (!FdDwcFriend_IsDuplicate(friend_list, FdDwcFriend_GlobalDat.cnt->sync_index, profile_id)) {
                    FdDwcFriend_HandleGpResult(FdGp_GetBuddyIndex(FdDwcFriend_GlobalDat.cnt->gp_conn, profile_id, &buddy_idx));
                    if (buddy_idx == -1) {
                        FdDwcFriend_SendBuddyRequest(profile_id);
                        FdDwcAcc_SetFriendPending(&friend_list[FdDwcFriend_GlobalDat.cnt->sync_index], 1);
                    }
                }
            } else {
                FdDwcUserData *ud = FdDwcLogin_GetUserData();
                if (FdDwcAcc_GetFriendProfileId(ud, &friend_list[FdDwcFriend_GlobalDat.cnt->sync_index]) == -1) {
                    ud = FdDwcLogin_GetUserData();
                    FdDwcAcc_FormatFriendKey(ud, &friend_list[FdDwcFriend_GlobalDat.cnt->sync_index], key_buf);
                    cnt = FdDwcFriend_GlobalDat.cnt;
                    FdGp_ProfileSearch(cnt->gp_conn, 0, 0, 0, 0, key_buf, 0, 0, FD_FN_PTR(FdDwcFriend_OnProfileSearch), cnt->sync_index);
                    FdDwcFriend_GlobalDat.cnt->sync_phase = 2;
                    return;
                }
            }
        }
        FdDwcFriend_GlobalDat.cnt->sync_index++;
    }
}
