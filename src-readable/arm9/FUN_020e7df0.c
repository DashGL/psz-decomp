// FUN_020e7df0 - readable. matched: src/arm9/FUN_020e7df0.c
/* Process SYN/ACK handshake timeouts and retry broadcasts during matchmaking sync states. */
#include "psz_arm9_final_d.h"

int FdDwcMatch_ProcessCmdQueue(void)
{
    FdDwcMatchCnt *p, *q;
    u64 now, elapsed;
    int i;

    if (FdDwcMatch_GetCnt()->state == 9 || FdDwcMatch_GetCnt()->state == 16 || FdDwcMatch_GetCnt()->state == 17) {
        now = FdOs_GetTick();
        p = FdDwcMatch_GetCnt();
        elapsed = FD_TICKS_TO_MS_SHIFT(now, p->syn_timeout_tick);
    } else {
        return 1;
    }
    switch (FdDwcMatch_GetCnt()->state) {
    case 9:
        if (elapsed > 6000) {
            if (FdDwcMain_GetState() == 5 && FdDwcMatch_GetCnt()->syn_retry_cnt >= 5) {
                if (!FdDwcMatch_FailConnect(FdDwcMatch_GetCnt()->peer_profile_ids[0]))
                    return 0;
            } else {
                p = FdDwcMatch_GetCnt();
                p->syn_retry_cnt++;
                FdDwcMatch_SendSynAck(FdDwcMatch_GetCnt()->peer_aids[0], 3);
            }
        }
        break;
    case 16:
        if (elapsed > 6000) {
            p = FdDwcMatch_GetCnt();
            p->flag1ab++;
            if (FdDwcMatch_GetCnt()->flag1ab > 5) {
                if (!FdDwcMatch_GetCnt()->match_type || FdDwcMatch_GetCnt()->match_type == 1) {
                    FdDwcMatch_ForceCloseAll();
                    FdDwcMatch_NotifyMatchDone(1);
                } else {
                    if (!FdDwcMatch_DisconnectUnacked(FdDwcMatch_GetCnt()->syn_ack_bitmap))
                        return 0;
                    if (FdDwcMatch_GetCnt()->connected_count) {
                        FdDwcMatch_GetCnt()->flag1ab = 0;
                        p = FdDwcMatch_GetCnt();
                        p->syn_timeout_tick = FdOs_GetTick();
                    } else if (!FdDwcMatch_CancelPeer(FdDwcMatch_GetCnt()->match_opt_flag)) {
                        return 0;
                    }
                }
            } else {
                i = 1;
                if (FD_AS_S32(FdDwcMatch_GetCnt()->connected_count) >= 1) {
                    do {
                        p = FdDwcMatch_GetCnt();
                        q = FdDwcMatch_GetCnt();
                        if (!(p->syn_ack_bitmap & (1u << q->peer_aids[i])))
                            FdDwcMatch_SendSynAck(FdDwcMatch_GetCnt()->peer_aids[i], 2);
                        i++;
                    } while (i <= FdDwcMatch_GetCnt()->connected_count);
                }
            }
        }
        break;
    case 17:
        if (elapsed > FdDwcMatch_GetCnt()->rtt_half)
            FdDwcMatch_OnStepDone(4);
        break;
    }
    return 1;
}
