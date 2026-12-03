// FUN_020e0ee4 - readable. matched: src/arm9/FUN_020e0ee4.c
/* Pump the main DWC FriendsMatch state machine across availability check, GP init, login, friend sync, match, and transport. */
#include "psz_arm9_final_d.h"

void FdDwcMain_ProcessFriendsMatch(void)
{
    if (FdDwcInet_CheckLink())
        FdDwcMain_OnLinkDown();
    if (!FdDwcMain_CntUnk || !FdDwcMain_CntUnk->state || FdDwcErr_IsError())
        return;
    switch (FdDwcMain_CntUnk->state) {
    case 1:
        switch (FdGs_CheckAvailable()) {
        case 1:
            if (FdDwcMain_HandleGpErr(FdGp_Initialize(&FdDwcMain_CntUnk->gp_conn, FdDwcMain_CntUnk->product_id, 16, 11)))
                return;
            if (FdDwcMain_HandleGpErr(FdGp_SetCallback(&FdDwcMain_CntUnk->gp_conn, 0, FD_FN_PTR(FdDwcMain_OnGpError), 0)))
                return;
            if (FdDwcMain_HandleGpErr(FdGp_SetCallback(&FdDwcMain_CntUnk->gp_conn, 3, FD_FN_PTR(FdDwcMain_OnGpRecvBuddyMsg), 0)))
                return;
            if (FdDwcMain_HandleGpErr(FdGp_SetCallback(&FdDwcMain_CntUnk->gp_conn, 7, FD_FN_PTR(FdDwcFriend_OnBuddyStatus), 0)))
                return;
            if (FdDwcMain_HandleGpErr(FdGp_SetCallback(&FdDwcMain_CntUnk->gp_conn, 1, FD_FN_PTR(FdDwcFriend_OnBuddyRequest), 0)))
                return;
            if (FdDwcMain_HandleGpErr(FdGp_SetCallback(&FdDwcMain_CntUnk->gp_conn, 2, FD_FN_PTR(FdDwcFriend_OnBuddyAuth), 0)))
                return;
            FdDwcMain_SetState(2);
            FdDwcLogin_Start();
            break;
        case 2:
            FdDwcLogin_SetError(3, -20110);
            return;
        case 3:
            FdDwcLogin_SetError(4, -20101);
            return;
        }
        break;
    case 2:
        FdDwcLogin_Process();
        break;
    case 3:
    case 4:
        FdDwcFriend_Process();
        FdDwcMatch_Process(0);
        break;
    case 5:
        FdDwcMatch_Process(1);
        FdDwcFriend_Process();
        break;
    case 6:
        FdDwcTrans_Process();
        FdDwcFriend_Process();
        if (FdDwcMain_CntUnk->match_type == 2 || FdDwcMain_CntUnk->match_type == 3)
            FdDwcMatch_Process(1);
        else if (FdDwcMain_CntUnk->gt2_sock)
            FdDwcMatch_Process(0);
        break;
    }
    if (FdDwcMain_CntUnk->qr2_shutdown_flag == 1) {
        if (FdDwcMain_CntUnk->qr2_rec) {
            FdQr2_Shutdown(FdDwcMain_CntUnk->qr2_rec);
            FdDwcMain_CntUnk->qr2_rec = 0;
        }
        FdDwcMain_CntUnk->qr2_shutdown_flag = 0;
    }
}
