// FUN_020e92f8 - readable. matched: src/arm9/FUN_020e92f8.c
/* Handle NAT negotiation completion by initiating GT2 connect or scheduling retry/fallback. */
#include "psz_arm9_final_d.h"

void FdDwcMatch_OnNatNegResult(int result, u32 unused, void *address, void *request)
{
    FdDwcMatchCnt *p, *q, *r;
    u32 slot;
    int category, code;
    u64 tick;
    char text[12];
    char *endpoint;

    if (FdDwcMatch_GetCnt()->state != 6 && FdDwcMatch_GetCnt()->state != 11)
        return;
    if (!request)
        return;
    if (!result) {
        FD_AS_NNREQ(request)->cookie = 0;
        FdDwcMatch_GetCnt()->cur_peer_slot++;
        slot = FdDwcMatch_GetCnt()->cur_peer_slot;
        if (FD_AS_NNREQ(request)->is_client) {
            FdDwcMatch_GetCnt()->peer_ips[slot] = FD_AS_SOCKADDR(address)->address;
            FdDwcMatch_GetCnt()->peer_ports[slot] = FD_HTONS_S32(FD_AS_SOCKADDR(address)->port);
            FdDwcMatch_GetCnt()->nn_retry_cnt = 0;
            FdDwcMatch_GetCnt()->nn_last_cookie = 0;
            p = FdDwcMatch_GetCnt();
            FD_ZERO_NN_START_TICK(p);
            if (FdDwcMatch_GetCnt()->state == 11)
                FdDwcMatch_SetState(12);
            else
                FdDwcMatch_SetState(7);
            FdDwcMatch_GetCnt()->retry_cnt = 0;
            OS_SNPrintf(text, 12, FdDwcMatch_FmtIntDat, FdDwcMatch_GetCnt()->my_profile_id);
            p = FdDwcMatch_GetCnt();
            q = FdDwcMatch_GetCnt();
            r = FdDwcMatch_GetCnt();
            endpoint = FdGt2_AddressToString(q->peer_ips[slot], r->peer_ports[slot], 0);
            q = FdDwcMatch_GetCnt();
            code = FdGt2_Connect(*p->gt2_sock_ptr, 0, endpoint, text, -1, 5000, q->gt2_callbacks, 0);
            if (code == 1) {
                FdDwcMatch_OnGt2MemErr(code);
                return;
            }
            if (code) {
                if (FdDwcMatch_CancelPeer(FdDwcMatch_GetCnt()->peer_profile_ids[slot]))
                    return;
            }
        } else {
            if (address) {
                slot--;
                FdDwcMatch_GetCnt()->peer_ips[slot] = FD_AS_SOCKADDR(address)->address;
                FdDwcMatch_GetCnt()->peer_ports[slot] = FD_HTONS_S32(FD_AS_SOCKADDR(address)->port);
            }
            p = FdDwcMatch_GetCnt();
            tick = FdOs_GetTick();
            FD_SET_GT2_WAIT_TICK(p, tick);
            FdDwcMatch_SetState(7);
        }
    } else {
        if (!FD_AS_NNREQ(request)->cookie)
            return;
        category = FdDwcMatch_ClassifyNatNegErr(result);
        if (category != 2 && category != 1 && category != 3)
            return;
        if (!FD_AS_NNREQ(request)->is_client) {
            if (category == 1 || category == 3 || (category == 2 && FD_AS_NNREQ(request)->retry_count >= 1)) {
                FD_AS_NNREQ(request)->cookie = 0;
                if (FdDwcMatch_RetryOrNextPeer(0)) {
                    p = FdDwcMatch_GetCnt();
                    q = FdDwcMatch_GetCnt();
                    if (FdDwcMatch_FailConnect(p->peer_profile_ids[q->connected_count]))
                        return;
                }
                return;
            }
            FD_AS_NNREQ(request)->retry_count++;
            if (FdDwcMatch_HandleNatNegErr(FdDwcMatch_BeginNatNeg(request)))
                return;
            return;
        }
        p = FdDwcMatch_GetCnt();
        tick = FdOs_GetTick();
        FD_SET_NN_START_TICK(p, tick);
        if (category == 1 || category == 3 || (category == 2 && FdDwcMatch_GetCnt()->nn_retry_cnt >= 1)) {
            FD_AS_NNREQ(request)->cookie = 0;
            if (FdDwcMatch_GetCnt()->match_type == 3 || FdDwcMatch_GetCnt()->match_type == 2) {
                if (!FdDwcMatch_RetryOrNextPeer(1))
                    return;
            } else if (!FdDwcMatch_RetryOrNextPeer(0)) {
                return;
            }
            FdDwcMatch_GetCnt()->nn_retry_cnt = 0;
            FdDwcMatch_GetCnt()->nn_last_cookie = 0;
            p = FdDwcMatch_GetCnt();
            FD_ZERO_NN_START_TICK(p);
            p = FdDwcMatch_GetCnt();
            q = FdDwcMatch_GetCnt();
            if (FdDwcMatch_CancelPeer(p->peer_profile_ids[q->connected_count + 1]))
                return;
        }
    }
}
