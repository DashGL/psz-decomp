// FUN_020e6b94 - readable. matched: src/arm9/FUN_020e6b94.c
/* Send or defer a matchmaking reservation command to the chosen host peer. */
#include "psz_arm9_final_d.h"

int FdDwcMatch_SendResvCmd(u32 profile_id, int is_delayed)
{
    u32 vals[3];
    int count, cmd_type;

    if (is_delayed || (!FdDwcMatch_GetCnt()->qr2_retry && !FdDwcMatch_GetCnt()->qr2_port)) {
        FdDwcMatch_GetCnt()->resv_wait_flag = 1;
        FdDwcMatch_GetCnt()->resv_wait_tick = FdOs_GetTick();
        FdDwcMatch_GetCnt()->peer_profile_ids[0] = profile_id;
        FdDwcMatch_GetCnt()->search_profile_id = 0;
        return 0;
    }
    if (!FdDwcMatch_GetCnt()->match_type) {
        void *srv = FdSb_GetServer(FdDwcMatch_GetCnt()->sb_handle, 0);
        FdDwcMatchCnt *c0 = FdDwcMatch_GetCnt();
        FdDwcMatchCnt *c1, *c2, *c3;
        c0->peer_profile_ids[0] = FdSb_ServerGetIntValue(srv, FdDwcMatch_KeyPidDat, 0);
        c1 = FdDwcMatch_GetCnt();
        c1->sb_ips[0] = FdSb_ServerGetPublicIp(srv);
        c2 = FdDwcMatch_GetCnt();
        c2->sb_ports[0] = FdSb_ServerGetPublicPort(srv);
        c3 = FdDwcMatch_GetCnt();
        c3->search_profile_id = FdDwcMatch_GetCnt()->peer_profile_ids[0];
        count = 1;
    } else {
        if (FdDwcMatch_GetCnt()->match_type == 1)
            FdDwcMatch_GetCnt()->peer_profile_ids[0] = profile_id;
        FdDwcMatch_GetCnt()->search_profile_id = profile_id;
        vals[1] = FdDwcMatch_GetCnt()->qr2_retry;
        vals[2] = FdDwcMatch_GetCnt()->qr2_port;
        count = 3;
    }
    FdDwcMatch_GetCnt()->resv_delay_ms = 6000;
    FdDwcMatch_GetCnt()->resv_delay_tick = FdOs_GetTick();
    FdDwcMatch_GetCnt()->resv_wait_flag = 0;
    if (FdDwcMatch_GetCnt()->host_profile_id)
        cmd_type = 11;
    else
        cmd_type = 1;
    vals[0] = FdDwcMatch_GetCnt()->match_type;
    {
        FdDwcMatchCnt *c4 = FdDwcMatch_GetCnt();
        FdDwcMatchCnt *c5 = FdDwcMatch_GetCnt();
        return FdDwcMatch_SendCommand(cmd_type, profile_id, c4->sb_ips[0], c5->sb_ports[0], vals, count);
    }
}
