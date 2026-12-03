// FUN_020e5714 - readable. matched: src/arm9/FUN_020e5714.c
/* Choose direct LAN/public route or NatNeg negotiation for a discovered peer server and begin connection setup. */
#include "psz_arm9_final_d.h"

int FdDwcMatch_StartNatNegOrDirect(int is_client, u32 cookie, void *server)
{
    u32 slot = FdDwcMatch_GetCnt()->cur_peer_slot;
    int status = 0, use_natneg;
    FdDwcMatchCnt *cnt, *first;
    u32 ip_key, local_ip, local_pair[2], remote_ip;
    u16 remote_port;

    if (!is_client) {
        first = FdDwcMatch_GetCnt();
        cnt = FdDwcMatch_GetCnt();
        cookie = (first->my_profile_id & 0xffffu) | (FD_AS_U32(cnt->nn_cookie_rand) << 16);
        if (FdSb_ServerHasPrivateAddr(server)) {
            ip_key = FdSb_ServerGetPublicIp(server);
            if (ip_key == FdSb_GetMyPublicIp(FdDwcMatch_GetCnt()->sb_handle)) {
                cnt = FdDwcMatch_GetCnt();
                cnt->peer_ips[slot] = FdSb_ServerGetPrivateIp(server);
                cnt = FdDwcMatch_GetCnt();
                cnt->peer_ports[slot] = FdSb_ServerGetPrivatePort(server);
                use_natneg = 0;
            } else
                use_natneg = 1;
        } else {
            local_ip = FD_AS_U16(FdNet_GetLocalIp());
            if (FD_AS_U16(local_ip) == 0xa8c0 ||
                ((local_ip & 255) == 0xac && (local_ip & 0xff00) >= 0x1000 && (local_ip & 0xff00) <= 0x1f00) ||
                (local_ip & 255) == 10)
                use_natneg = 1;
            else {
                cnt = FdDwcMatch_GetCnt();
                cnt->peer_ips[slot] = FdSb_ServerGetPublicIp(server);
                cnt = FdDwcMatch_GetCnt();
                cnt->peer_ports[slot] = FdSb_ServerGetPublicPort(server);
                use_natneg = 0;
            }
        }
        if (use_natneg) {
            cnt = FdDwcMatch_GetCnt();
            cnt->nn_cookie_rand = FdDwcUtil_Rand(65536);
            FdDwcMatch_GetCnt()->nn_cookie = cookie;
        } else {
            local_pair[0] = FdNet_GetLocalIp();
            local_pair[1] = FdGt2_GetLocalPort(*FdDwcMatch_GetCnt()->gt2_sock_ptr);
            cnt = FdDwcMatch_GetCnt();
            remote_ip = FdSb_ServerGetPublicIp(server);
            remote_port = FdSb_ServerGetPublicPort(server);
            {
                int cmd_err = FdDwcMatch_SendCommand(6, cnt->peer_profile_ids[slot], remote_ip, remote_port, local_pair, 2);
                FdDwcMatch_GetCnt()->cmd_retry_cnt = 0;
                if (cmd_err)
                    return 2;
            }
            FdDwcMatch_GetCnt()->nn_cookie = 0;
        }
        FdDwcMatch_GetCnt()->nn_is_client = 0;
        FdDwcMatch_GetCnt()->nn_port_flag = 0;
        cnt = FdDwcMatch_GetCnt();
        cnt->nn_port = FdSb_ServerGetPublicPort(server);
        cnt = FdDwcMatch_GetCnt();
        cnt->nn_ip = FdSb_ServerGetPublicIp(server);
    } else {
        FdDwcMatch_GetCnt()->nn_is_client = 1;
        FdDwcMatch_GetCnt()->nn_port_flag = 0;
        FdDwcMatch_GetCnt()->nn_port = 0;
        FdDwcMatch_GetCnt()->nn_ip = 0;
        FdDwcMatch_GetCnt()->nn_cookie = cookie;
        use_natneg = 1;
    }
    if (use_natneg)
        status = FdDwcMatch_BeginNatNeg(&FdDwcMatch_GetCnt()->nn_is_client);
    else {
        ip_key = FdGt2_GetLocalIp(*FdDwcMatch_GetCnt()->gt2_sock_ptr);
        cnt = FdDwcMatch_GetCnt();
        FdDwcMatch_OnNatNegResult(0, ip_key, 0, &cnt->nn_is_client);
        cnt = FdDwcMatch_GetCnt();
        FD_ZERO_GT2_WAIT_TICK(cnt);
    }
    return status;
}
