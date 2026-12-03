// FUN_020245b4 - readable. matched: src/arm9/FUN_020245b4.c
/* Reliably transmit a two-part TCP payload with ACK polling, zero-window probing, and timeouts. */
#include "psz_nns_arm_v4.h"

u32 CPSi_TcpSendRaw(const u8 *first_buf, u32 first_len, const u8 *second_buf, u32 second_len, CpsSoc4 *soc)
{
    u32 sent_total = 0, last_tick, wait_start, seq_before, acked_bytes, zero_probe = 0;

    soc->ack_count = 0;
    last_tick = NNS4_TICK_TO_CPS(OS_GetTick4());
    while (g_CpsState4Unk.link_is_up_fn() && first_len && soc->state == CPS_TCP_STATE_ESTABLISHED_V4 &&
           NNS4_S32(NNS4_TICK_TO_CPS(OS_GetTick4()) - last_tick) < CPS_TCP_SEND_TIMEOUT_TICKS) {
        seq_before = soc->snd_nxt;
        CPSi_TcpSendTwoPart4(first_buf, first_len, second_buf, second_len, soc, zero_probe);
        wait_start = NNS4_TICK_TO_CPS(OS_GetTick4());
        for (;;) {
            CPSi_YieldOrSleep4();
            if (!g_CpsState4Unk.link_is_up_fn() || soc->state != CPS_TCP_STATE_ESTABLISHED_V4 ||
                soc->snd_nxt == soc->snd_una ||
                NNS4_S32(NNS4_TICK_TO_CPS(OS_GetTick4()) - wait_start) >= CPS_TCP_ACK_WAIT_TICKS ||
                (zero_probe && soc->peer_window))
                break;
        }
        acked_bytes = soc->snd_una - seq_before;
        if (acked_bytes > soc->snd_nxt - seq_before)
            acked_bytes = 0;
        sent_total += acked_bytes;
        if (acked_bytes)
            last_tick = NNS4_TICK_TO_CPS(OS_GetTick4());
        soc->snd_nxt = soc->snd_una;
        if (soc->state == CPS_TCP_STATE_ESTABLISHED_V4 && !soc->peer_window && !acked_bytes) {
            if (!zero_probe) {
                wait_start = NNS4_TICK_TO_CPS(OS_GetTick4());
                while (g_CpsState4Unk.link_is_up_fn() &&
                       NNS4_S32(NNS4_TICK_TO_CPS(OS_GetTick4()) - wait_start) < CPS_TCP_ACK_WAIT_TICKS) {
                    CPSi_YieldOrSleep4();
                    if (soc->peer_window)
                        break;
                }
                if (!soc->peer_window)
                    zero_probe = 1;
            }
        } else
            zero_probe = 0;
        if (acked_bytes < first_len) {
            first_buf += acked_bytes;
            first_len -= acked_bytes;
        } else {
            u32 carry_off = acked_bytes - first_len;

            first_buf = NNS4_PTR_ADD_U32(second_buf, carry_off);
            second_buf = 0;
            first_len = second_len - carry_off;
            second_len = 0;
        }
    }
    return sent_total;
}
