// FUN_020244b4 - readable. matched: src/arm9/FUN_020244b4.c
/* Transmit TCP segments up to the peer window and MSS limit, yielding after each segment. */
#include "psz_nns_arm_v4.h"

u32 CPSi_TcpSendChunk(const u8 *src_buf, u32 byte_len, CpsSoc4 *soc, s32 probe_mode)
{
    u32 seg_len;
    u32 win_rem;
    s32 prev_acks = soc->ack_count;
    s32 burst_budget;

    if (probe_mode)
        win_rem = 1;
    else
        win_rem = soc->peer_window;
    burst_budget = (prev_acks << 1) + 4;
    while (byte_len && soc->state == CPS_TCP_STATE_ESTABLISHED_V4) {
        u16 max_seg = g_CpsState4.mss_limit;
        s32 cur_acks = soc->ack_count;

        seg_len = soc->peer_mss;
        if (seg_len >= win_rem)
            seg_len = win_rem;
        if (max_seg < seg_len)
            seg_len = max_seg;
        if (!probe_mode)
            seg_len = NNS4_ALIGN_DOWN_2(seg_len);
        if (byte_len < seg_len)
            seg_len = byte_len;
        burst_budget += cur_acks - prev_acks;
        prev_acks = cur_acks;
        if (burst_budget-- == 0)
            seg_len = 0;
        if (!seg_len)
            break;
        win_rem -= seg_len;
        CPSi_TransmitTcpSegment(src_buf, seg_len, soc, CPS_TCP_FLAG_PSH_ACK, 0);
        OS_YieldThread4();
        src_buf += seg_len;
        byte_len -= seg_len;
    }
    return seg_len;
}
