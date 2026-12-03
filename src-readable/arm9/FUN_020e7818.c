// FUN_020e7818 - readable. matched: src/arm9/FUN_020e7818.c
/* Cancel an active matchmaking session and tear down pending reservations and sockets. */
#include "psz_arm9_final_d.h"

void FdDwcMatch_CancelMatch(void)
{
    FdDwcMatch_GetCnt()->match_opt_flag = 0;
    if (FdDwcMatch_GetCnt()->state == 2) {
        FdDwcMatch_FinishCancel();
        return;
    }
    FdDwcMatch_GetCnt()->close_lock = 1;
    if (FdDwcMatch_GetCnt()->match_type == 3) {
        FdDwcMatch_GetCnt()->close_lock = 1;
        if (FdDwcMatch_GetCnt()->connected_count)
            FdGt2_CloseAllConns(*FdDwcMatch_GetCnt()->gt2_sock_ptr);
        else {
            if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendCancelCmd(FdDwcMatch_GetCnt()->peer_profile_ids[0])))
                return;
        }
        FdDwcMatch_FinishCancel();
        return;
    } else {
        if (FdDwcMatch_GetCnt()->state == 4 ||
            FdDwcMatch_GetCnt()->state == 5 ||
            FdDwcMatch_GetCnt()->state == 6 ||
            FdDwcMatch_GetCnt()->state == 7 ||
            FdDwcMatch_GetCnt()->state == 11 ||
            FdDwcMatch_GetCnt()->state == 12) {
            if (FdDwcMatch_GetCnt()->search_profile_id) {
                if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendCancelCmd(FdDwcMatch_GetCnt()->peer_profile_ids[0])))
                    return;
            }
            if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendCancelToPeers()))
                return;
        }
        if (FdDwcMatch_GetCnt()->nn_cookie) {
            FdNatNeg_RemoveByCookie(FdDwcMatch_GetCnt()->nn_cookie);
            FdDwcMatch_GetCnt()->nn_cookie = 0;
        }
        if (FdDwcMatch_GetCnt()->connected_count) {
            FdDwcMatch_GetCnt()->close_lock = 1;
            FdGt2_CloseAllConns(*FdDwcMatch_GetCnt()->gt2_sock_ptr);
        }
    }
    FdDwcMatch_FinishCancel();
}
