// FUN_020e67b4 - readable. matched: src/arm9/FUN_020e67b4.c
/* Evaluate an incoming matchmaking reservation request and pick the reply command. */
#include "psz_arm9_final_d.h"

u8 FdDwcMatch_EvalResvRequest(int profile_id, u32 ip, u16 port, u32 req_type, int force)
{
    u8 reply;

    switch (FdDwcMatch_GetCnt()->match_type) {
    case 1:
        if (!FdGp_IsBuddy(FdDwcMatch_GetCnt()->gp_conn, profile_id) || FdDwcFriend_GetIndex(profile_id) == -1) {
            reply = 0xff;
            break;
        }
        if (!FdDwcMatch_IsAllowedFriend(profile_id)) {
            reply = 3;
            break;
        }
        /* fall through */
    case 0:
        if (req_type != FdDwcMatch_GetCnt()->match_type ||
            FdDwcMatch_GetCnt()->close_lock ||
            FdDwcMatch_GetCnt()->cur_peer_slot == FdDwcMatch_GetCnt()->peer_limit ||
            (FdDwcMatch_GetCnt()->closed_flag && FdDwcMatch_GetCnt()->qr2_match_flag == FdDwcMatch_GetCnt()->my_profile_id)) {
            reply = 3;
            if (!FdDwcMatch_GetCnt()->match_type &&
                !FD_QR2_STATE_CHANGED(FdDwcMatch_GetCnt()->qr2_rec) &&
                FdDwcMatch_GetCnt()->closed_flag &&
                FdDwcMatch_GetCnt()->qr2_match_flag == FdDwcMatch_GetCnt()->my_profile_id)
                FdQr2_SendStateChanged(FdDwcMatch_GetCnt()->qr2_rec);
            break;
        }
        if ((FdDwcMatch_GetCnt()->state != 3 && FdDwcMatch_GetCnt()->state != 4) ||
            (!FdDwcMatch_GetCnt()->qr2_retry && !FdDwcMatch_GetCnt()->qr2_port) ||
            (!ip && !port)) {
            reply = 4;
            break;
        }
        if (FdDwcMatch_GetCnt()->search_profile_id) {
            if (profile_id == FdDwcMatch_GetCnt()->search_profile_id) {
                if (force || (FD_AS_S32(FdDwcMatch_GetCnt()->my_profile_id) < profile_id && profile_id != FdDwcMatch_GetCnt()->host_profile_id))
                    reply = 2;
                else
                    reply = 0xff;
            } else {
                if (force || (FD_AS_S32(FdDwcMatch_GetCnt()->my_profile_id) < profile_id && !FdDwcMatch_GetCnt()->host_profile_id)) {
                    if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendCancelCmd(FdDwcMatch_GetCnt()->search_profile_id)))
                        return 0xff;
                    reply = 2;
                } else
                    reply = 3;
            }
        } else
            reply = 2;
        break;
    case 2:
        if (!FdGp_IsBuddy(FdDwcMatch_GetCnt()->gp_conn, profile_id) || FdDwcFriend_GetIndex(profile_id) == -1) {
            reply = 0xff;
            break;
        }
        if (req_type != 3 || FdDwcMatch_GetCnt()->cur_peer_slot == FdDwcMatch_GetCnt()->peer_limit) {
            reply = 3;
            break;
        }
        if (FdDwcMatch_AuxGlobalDat.opt_flag_1c == 1 && FdDwcMatch_AuxGlobalDat.opt_flag_1d == 1) {
            reply = 19;
            break;
        }
        if (FdDwcMatch_GetCnt()->state != 10 ||
            (!FdDwcMatch_GetCnt()->qr2_retry && !FdDwcMatch_GetCnt()->qr2_port) ||
            (!ip && !port)) {
            reply = 4;
            break;
        }
        reply = 2;
        break;
    }

    return reply;
}
