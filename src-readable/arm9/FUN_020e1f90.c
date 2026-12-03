// FUN_020e1f90 - readable. matched: src/arm9/FUN_020e1f90.c
/* Handle GP connect completion: finalize authentic profile login (setting status and QR2) or kick off new-profile verification. */
#include "psz_arm9_final_d.h"

void FdDwcLogin_OnGpConnect(void *gp_conn, const FdDwcLoginMsg *msg, int unused_arg)
{
    FdDwcLogin_GlobalDat.cnt->login_busy = 0;
    if (msg->result == 0) {
        FdDwcLogin_GlobalDat.cnt->last_msg = *msg;
        if (FdDwcLogin_GlobalDat.cnt->state == 2) {
            if (FdDwcLogin_GlobalDat.cnt->user_data->profile_id == msg->profile_id) {
                FdDwcLogin_GlobalDat.cnt->state = 5;
                if (!FdDwcLogin_HandleGpResult(FdDwcFriend_SetStatusString(1, FdDwcLogin_StatusOnlineDat, 0))) {
                    FdDwcLogin_GlobalDat.cnt->cb(0, msg->profile_id, FdDwcLogin_GlobalDat.cnt->cb_arg);
                    if (!FdDwcMain_CheckBuddyReady()) {
                        if (!FdDwcMatch_InitQr2(msg->profile_id))
                            return;
                    }
                }
            } else
                FdDwcLogin_SetError(6, -60000);
        } else if (FdDwcLogin_GlobalDat.cnt->state == 3) {
            if (!FdDwcLogin_HandleGpResult(FdGp_GetInfo(gp_conn, msg->profile_id, 0, 0, FD_FN_PTR(FdDwcLogin_OnGpGetInfo), 0)))
                return;
        }
    } else
        FdDwcLogin_HandleGpResult(msg->result);
}
