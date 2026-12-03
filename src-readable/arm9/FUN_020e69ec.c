// FUN_020e69ec - readable. matched: src/arm9/FUN_020e69ec.c
/* Reserve a slot for an accepted peer and broadcast its profile and AID to connected peers. */
#include "psz_arm9_final_d.h"

int FdDwcMatch_AcceptResvPeer(u32 profile_id, u32 ip, u16 port)
{
    u32 notify_payload[2];
    FdDwcMatchCnt *dst, *src;
    int i;

    if (FdDwcMatch_GetCnt()->closed_flag && profile_id == FdDwcMatch_GetCnt()->qr2_match_flag)
        return 0;
    FdDwcMatch_GetCnt()->closed_flag = 1;
    FdDwcMatch_GetCnt()->qr2_match_flag = profile_id;
    FdDwcMatch_GetCnt()->resv_wait_flag = 0;
    FdDwcMatch_GetCnt()->resv_delay_ms = 0;
    FdQr2_SendStateChanged(FdDwcMatch_GetCnt()->qr2_rec);
    FdDwcMatch_GetCnt()->search_profile_id = 0;
    dst = FdDwcMatch_GetCnt();
    dst->peer_profile_ids[FdDwcMatch_GetCnt()->cur_peer_slot + 1] = profile_id;
    dst = FdDwcMatch_GetCnt();
    dst->sb_ips[FdDwcMatch_GetCnt()->cur_peer_slot + 1] = ip;
    dst = FdDwcMatch_GetCnt();
    dst->sb_ports[FdDwcMatch_GetCnt()->cur_peer_slot + 1] = port;
    FdDwcMatch_GetCnt()->field1b8 = ip;
    FdDwcMatch_GetCnt()->field1b4 = port;
    dst = FdDwcMatch_GetCnt();
    src = FdDwcMatch_GetCnt();
    dst->peer_aids[src->cur_peer_slot + 1] = FdDwcMatch_AllocAid();
    notify_payload[0] = profile_id;
    src = FdDwcMatch_GetCnt();
    notify_payload[1] = src->peer_aids[FdDwcMatch_GetCnt()->cur_peer_slot + 1];
    for (i = 1; i <= FdDwcMatch_GetCnt()->cur_peer_slot; i++) {
        FdDwcMatchCnt *c1 = FdDwcMatch_GetCnt();
        FdDwcMatchCnt *c2 = FdDwcMatch_GetCnt();
        FdDwcMatchCnt *c3 = FdDwcMatch_GetCnt();
        int status = FdDwcMatch_SendCommand(7, c1->peer_profile_ids[i], c2->sb_ips[i], c3->sb_ports[i], notify_payload, 2);
        if (status)
            return status;
    }
    FdDwcMatch_ResetSbRetry(1);
    return 0;
}
