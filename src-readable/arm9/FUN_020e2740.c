// FUN_020e2740 - readable. matched: src/arm9/FUN_020e2740.c
/* Pump the DWC friend-list subsystem: think GHTTP/GP, run buddy-list synchronization, and query reverse buddies. */
#include "psz_arm9_final_d.h"

void FdDwcFriend_Process(void)
{
    FdDwcFriendCnt *cnt;
    int match_count, idx, out_idx;

    if (!FdDwcFriend_GlobalDat.cnt || FdDwcErr_IsError())
        return;
    cnt = FdDwcFriend_GlobalDat.cnt;
    if (!cnt->friend_list) {
        if (cnt->gp_conn && *cnt->gp_conn)
            FdDwcFriend_ProcessGp();
        return;
    }
    if (FdDwcFriend_IsGhttpBusy() || FdGhttp_HasActiveReqs()) {
        FdDwcFriend_GlobalDat.running = 1;
        FdDwcFriend_GlobalDat.deferred = 0;
        FdGhttp_Think();
        FdDwcFriend_GlobalDat.running = 0;
        if (FdDwcFriend_GlobalDat.deferred == 1) {
            FdDwcFriend_GlobalDat.deferred = 0;
            FdGhttp_Cleanup();
        }
    }
    cnt = FdDwcFriend_GlobalDat.cnt;
    if (cnt->gp_conn && *cnt->gp_conn) {
        if (FdDwcFriend_ProcessGp())
            return;
        cnt = FdDwcFriend_GlobalDat.cnt;
        if (!cnt->state)
            return;
        if (cnt->friend_list && cnt->sync_phase != 3 && cnt->gp_ticks > 7) {
            if (cnt->sync_phase <= 1)
                FdDwcFriend_SyncBuddyList(cnt->friend_list, cnt->friend_count);
            cnt = FdDwcFriend_GlobalDat.cnt;
            if (FD_AS_INT(cnt->sync_index) >= cnt->friend_count) {
                cnt->sync_phase = 3;
                FdDwcFriend_GlobalDat.cnt->buddy_sync_rounds++;
            }
        }
    }
    cnt = FdDwcFriend_GlobalDat.cnt;
    if (cnt->buddy_sync_rounds < 2)
        return;
    if (cnt->gp_conn && *cnt->gp_conn) {
        out_idx = 0;
        match_count = 0;
        for (idx = 0; idx < FdDwcFriend_GlobalDat.cnt->friend_count; idx++) {
            if (FdDwcAcc_GetFriendType(&FdDwcFriend_GlobalDat.cnt->friend_list[idx]) == 3)
                match_count++;
        }
        if (!match_count) {
            FdDwcFriend_GlobalDat.cnt->buddy_sync_rounds = 0;
            FdDwcFriend_FinishSync();
            return;
        }
        FdDwcFriend_GlobalDat.cnt->batch_ids = FdDwcMem_Alloc(4, FD_AS_U32(match_count) * 4);
        if (!FdDwcFriend_GlobalDat.cnt->batch_ids) {
            FdDwcFriend_SetError(9, -70001);
            return;
        }
        for (idx = 0; idx < FdDwcFriend_GlobalDat.cnt->friend_count; idx++) {
            if (FdDwcAcc_GetFriendType(&FdDwcFriend_GlobalDat.cnt->friend_list[idx]) == 3) {
                FdDwcFriend_GlobalDat.cnt->batch_ids[out_idx] =
                    FdDwcAcc_GetFriendProfileId(FdDwcLogin_GetUserData(), &FdDwcFriend_GlobalDat.cnt->friend_list[idx]);
                out_idx++;
            }
        }
        if (FdDwcFriend_HandleGpResult(FdGp_GetReverseBuddiesList(FdDwcFriend_GlobalDat.cnt->gp_conn,
                                                                  FdDwcFriend_GlobalDat.cnt->batch_ids,
                                                                  match_count, 0, FdDwcFriend_OnReverseBuddies, 0)))
            return;
    }
    FdDwcFriend_GlobalDat.cnt->buddy_sync_rounds = 0;
}
