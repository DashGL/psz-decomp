// FUN_020e81c0 - readable. matched: src/arm9/FUN_020e81c0.c
/* Process close-wait handshake timeouts and retry close commands for unacknowledged peers. */
#include "psz_arm9_final_d.h"

int FdDwcMatch_ProcessNatNeg(void)
{
    u64 elapsed;

    if (FdDwcMatch_GetCnt()->state == 8 ||
        FdDwcMatch_GetCnt()->state == 14 ||
        FdDwcMatch_GetCnt()->state == 15) {
        u64 now = FdOs_GetTick();
        FdDwcMatchCnt *p = FdDwcMatch_GetCnt();
        u64 start = p->close_send_tick;
        elapsed = FD_TICKS_TO_MS_SHIFT(now, start);
    } else {
        return 1;
    }
    switch (FdDwcMatch_GetCnt()->state) {
    case 8:
        if (elapsed > 6000ULL) {
            if (!FdDwcMatch_SendCloseCmd(FdDwcMatch_GetCnt()->peer_profile_ids[0], 14))
                return 0;
        }
        break;
    case 14:
        if (elapsed > 6000ULL) {
            FdDwcMatch_GetCnt()->flag1ac++;
            if (FdDwcMatch_GetCnt()->flag1ac > 5) {
                if (!FdDwcMatch_DisconnectUnacked(FdDwcMatch_GetCnt()->close_ack_bitmap))
                    return 0;
                if (FdDwcMatch_GetCnt()->connected_count) {
                    FdDwcMatchCnt *p;
                    FdDwcMatch_GetCnt()->flag1ac = 0;
                    p = FdDwcMatch_GetCnt();
                    p->close_send_tick = FdOs_GetTick();
                } else
                    FdDwcMatch_NotifyMatchDone(2);
            } else {
                int i;
                for (i = 1; i <= FdDwcMatch_GetCnt()->connected_count; i++) {
                    if (!(FdDwcMatch_GetCnt()->close_ack_bitmap & (1 << FdDwcMatch_GetCnt()->peer_aids[i]))) {
                        if (!FdDwcMatch_SendCloseCmd(FdDwcMatch_GetCnt()->peer_profile_ids[i], 13))
                            return 0;
                    }
                }
            }
        }
        break;
    case 15:
        if (elapsed > FdDwcMatch_GetCnt()->field1b2)
            FdDwcMatch_NotifyMatchDone(2);
        break;
    }
    return 1;
}
