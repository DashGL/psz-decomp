// FUN_020e4640 - readable. matched: src/arm9/FUN_020e4640.c
/* Accept or reject an incoming GT2 peer connection attempt during DWC matchmaking, recording slot/AID and RTT. */
#include "psz_arm9_final_d.h"

void FdDwcMatch_OnGt2ConnectAttempt(u32 unused_sock, u32 conn, u32 ip, u32 port, int latency, const u8 *token, u32 unused_len)
{
    FdDwcGt2ConnInfo *info;
    u32 *slot;
    int conn_idx, half_rtt;

    if (!FdDwcMatch_GetCnt() || FdDwcMatch_GetCnt()->state != 7 || FdDwcMatch_GetCnt()->close_lock) {
        FdGt2_Reject(conn, FdDwcMatch_RejectStateDat, -1);
        return;
    }
    conn_idx = FdDwcMain_FindFreeConnIdx();
    if (conn_idx == -1) {
        FdGt2_Reject(conn, FdDwcMatch_RejectFullDat, -1);
        FdDwcMatch_SetError(6, FD_AS_INT(0xfffeabc4u));
        return;
    }
    if (ip != FdDwcMatch_GetCnt()->peer_ips[FdDwcMatch_GetCnt()->connected_count] ||
        port != FdDwcMatch_GetCnt()->peer_ports[FdDwcMatch_GetCnt()->connected_count]) {
        if (token[0] && FdDwcMatch_GetCnt()->peer_profile_ids[FdDwcMatch_GetCnt()->connected_count] == FdCrt_StrToUL(FD_AS_CCHAR_PTR(token), 0, 10)) {
            FdDwcMatch_GetCnt()->peer_ips[FdDwcMatch_GetCnt()->connected_count] = ip;
            FdDwcMatch_GetCnt()->peer_ports[FdDwcMatch_GetCnt()->connected_count] = FD_AS_U16(port);
        } else {
            FdGt2_Reject(conn, FdDwcMatch_RejectAuthDat, -1);
            return;
        }
    }
    FdDwcMatch_GetCnt()->gt2_wait_tick = 0;
    if (!FdGt2_Accept(conn, FdDwcMatch_GetCnt()->gt2_callbacks)) {
        FdDwcMatch_SetError(6, FD_AS_INT(0xfffec5e6u));
        return;
    }
    FdDwcMatch_ResetCmd();
    if (!FdDwcMatch_GetCnt()->connected_count) {
        half_rtt = latency >> 1;
        if (half_rtt >= 65535)
            half_rtt = 65535;
        FdDwcMatch_GetCnt()->rtt_half = FD_AS_U16(half_rtt);
    }
    slot = FdDwcMain_GetConnSlot(conn_idx);
    info = FdDwcMain_GetConnInfo(conn_idx);
    *slot = conn;
    FdDwcMatch_GetCnt()->connected_count++;
    info->index = FD_AS_U8(conn_idx);
    info->aid = FdDwcMatch_GetCnt()->peer_aids[FdDwcMatch_GetCnt()->connected_count - 1];
    info->_pad02 = 0;
    info->_pad04 = 0;
    FdGt2_SetConnData(conn, info);
    FdDwcMatch_OnStepDone(2);
}
