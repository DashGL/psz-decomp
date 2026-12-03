// FUN_020e1268 - readable. matched: src/arm9/FUN_020e1268.c
/* Initiate a friend-match connection to a friend index after verifying GP buddy status and available room capacity. */
#include "psz_arm9_final_d.h"

int FdDwcMain_ConnectToFriend(int friend_idx, FdDwcMatchedCb matched_cb, int cb_param, int eval_cb, int eval_param)
{
    int buddy_idx = -1;
    char count_buf[4];
    FdDwcGpBuddyStatus buddy_status;
    int profile_id, err_code;

    if (FdDwcErr_IsError() || FdDwcMain_CntPtr->state != 3)
        return 0;
    FdDwcMain_ClearConns();
    FdDwcMain_CntPtr->matched_cb = matched_cb;
    FdDwcMain_CntPtr->matched_cb_param = cb_param;
    FdDwcMain_SetState(5);
    profile_id = FdDwcFriend_GetProfileId(friend_idx);
    if (!profile_id || !FdGp_IsBuddy(&FdDwcMain_CntPtr->gp_conn, profile_id))
        err_code = 0xb;
    else {
        FdGp_GetBuddyIndex(&FdDwcMain_CntPtr->gp_conn, profile_id, &buddy_idx);
        FdGp_GetBuddyStatus(&FdDwcMain_CntPtr->gp_conn, buddy_idx, &buddy_status);
        if (buddy_status.status != 6)
            err_code = 0xb;
        else {
            u8 num_entry;
            count_buf[0] = '0';
            FdDwcMain_ExtractKeyVal(FdDwcMain_KeyMaxEntryDat, count_buf, buddy_status.location_str, '/');
            err_code = FD_AS_U8(FdCrt_StrToUL(count_buf, 0, 10));
            FdDwcMain_ExtractKeyVal(FdDwcMain_KeyNumEntryDat, count_buf, buddy_status.location_str, '/');
            num_entry = FdCrt_StrToUL(count_buf, 0, 10);
            if (num_entry == err_code)
                err_code = 0xd;
            else {
                FdDwcMatch_ConnectPeer(profile_id, FdDwcMain_OnMatchDone, 0, eval_cb, eval_param);
                return 1;
            }
        }
    }
    FdDwcErr_Set(err_code, 0);
    FdDwcMain_CntPtr->matched_cb(err_code, 0, 1, 0, 0, FdDwcMain_CntPtr->matched_cb_param);
    if (FdDwcMain_CntPtr && FdDwcMain_CntPtr->state == 5) {
        FdDwcMain_SetState(3);
        FdDwcFriend_SetStatusString(1, FdDwcMain_StatusOnlineDat, 0);
    }
    return 1;
}
