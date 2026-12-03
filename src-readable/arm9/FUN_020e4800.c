// FUN_020e4800 - readable. matched: src/arm9/FUN_020e4800.c
/* Handle GT2 outbound connect completion during DWC matchmaking: retry on timeout, cancel on error, or bind slot on success. */
#include "psz_arm9_final_d.h"

void FdDwcMatch_OnGt2Connected(u32 conn, int status, u32 unused_msg, u32 unused_len)
{
    FdDwcMatchCnt *a, *b, *c, *d, *e;
    char *addr_str;
    FdDwcGt2ConnInfo *info;
    u32 *slot;
    int conn_idx, gt2_res;
    char token_buf[12];

    if (!FdDwcMatch_GetCnt() || (FdDwcMatch_GetCnt()->state != 7 && FdDwcMatch_GetCnt()->state != 12))
        return;
    switch (status) {
    case 5:
        return;
    case 6:
        a = FdDwcMatch_GetCnt();
        a->retry_cnt = FD_AS_U8(a->retry_cnt + 1);
        if (FdDwcMatch_GetCnt()->retry_cnt > 5) {
            FdDwcMatch_GetCnt()->retry_cnt = 0;
            a = FdDwcMatch_GetCnt();
            b = FdDwcMatch_GetCnt();
            FdDwcMatch_CancelPeer(a->peer_profile_ids[b->cur_peer_slot]);
            break;
        }
        a = FdDwcMatch_GetCnt();
        OS_SNPrintf(token_buf, 12, FdDwcMatch_FmtIntDat, a->my_profile_id);
        a = FdDwcMatch_GetCnt();
        b = FdDwcMatch_GetCnt();
        c = FdDwcMatch_GetCnt();
        d = FdDwcMatch_GetCnt();
        e = FdDwcMatch_GetCnt();
        addr_str = FdGt2_AddressToString(b->peer_ips[c->cur_peer_slot], d->peer_ports[e->cur_peer_slot], 0);
        b = FdDwcMatch_GetCnt();
        gt2_res = FdGt2_Connect(*a->gt2_sock_ptr, 0, addr_str, token_buf, -1, 5000, b->gt2_callbacks, 0);
        if (gt2_res == 1) {
            FdDwcMatch_OnGt2MemErr();
            break;
        }
        if (gt2_res) {
            a = FdDwcMatch_GetCnt();
            b = FdDwcMatch_GetCnt();
            if (!FdDwcMatch_CancelPeer(a->peer_profile_ids[b->cur_peer_slot]))
                return;
        }
        break;
    default:
        a = FdDwcMatch_GetCnt();
        b = FdDwcMatch_GetCnt();
        if (!FdDwcMatch_CancelPeer(a->peer_profile_ids[b->connected_count + 1]))
            return;
        break;
    case 0:
        conn_idx = FdDwcMain_FindFreeConnIdx();
        if (conn_idx == -1) {
            FdDwcMatch_SetError(6, FD_AS_INT(0xfffeabc4u));
            break;
        }
        slot = FdDwcMain_GetConnSlot(conn_idx);
        info = FdDwcMain_GetConnInfo(conn_idx);
        *slot = conn;
        a = FdDwcMatch_GetCnt();
        a->connected_count = FD_AS_U8(a->connected_count + 1);
        info->index = FD_AS_U8(conn_idx);
        info->_pad02 = 0;
        info->_pad04 = 0;
        a = FdDwcMatch_GetCnt();
        b = FdDwcMatch_GetCnt();
        info->aid = a->peer_aids[b->connected_count];
        FdGt2_SetConnData(conn, info);
        if (FdDwcMatch_GetCnt()->state == 12)
            FdDwcMatch_OnStepDone(0);
        else
            FdDwcMatch_OnStepDone(1);
        break;
    }
}
