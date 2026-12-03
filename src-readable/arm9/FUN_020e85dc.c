// FUN_020e85dc - readable. matched: src/arm9/FUN_020e85dc.c
/* Advance the suspend acknowledgement handshake and resend timed-out poll requests. */
#include "psz_arm9_final_d.h"

void FdDwcMatch_ProcessClosing(void)
{
    FdDwcSuspendCtrl *h;
    FdDwcMatchCnt *a, *b, *c;
    u32 bits, attempts;
    int i, status;

    if (!FdDwcMatch_AuxGlobalDat.suspend_ctrl || !FdDwcMatch_AuxGlobalDat.suspend_ctrl->active ||
        FdDwcMatch_GetCnt()->match_type == 2 || FdDwcMatch_GetCnt()->match_type == 3)
        return;
    if (FdDwcMatch_GetCnt()->state == 19) {
        bits = FdDwcMatch_GetPeerBitmap(0);
        h = FdDwcMatch_AuxGlobalDat.suspend_ctrl;
        if (h->ack_mask == bits) {
            if (h->desired_mask == bits) {
                a = FdDwcMatch_GetCnt();
                a->peer_limit = FdDwcMatch_GetCnt()->connected_count;
                a = FdDwcMatch_GetCnt();
                a->cmd_state = FdDwcMatch_GetCnt()->connected_count - 1;
                FdDwcMatch_OnStepDone(0);
                return;
            }
            h->sent_tick = FdOs_GetTick();
            h->ack_mask = 0;
            if (!FdDwcMatch_GetCnt()->match_type) {
                FdDwcMatch_SetState(3);
                FdDwcMatch_GetCnt()->sb_update_flag = 2;
                a = FdDwcMatch_GetCnt();
                a->sb_update_tick = FdOs_GetTick();
            } else {
                FdDwcMatch_SetState(4);
                FdDwcMatch_FindNextFriend(1, 0, 0);
            }
            return;
        }
        attempts = h->attempts;
        if (FD_TICKS_TO_MS_SHIFT(FdOs_GetTick(), h->sent_tick) >= FD_TICKS_TO_MS_SIGNED(attempts)) {
            if (attempts > 5) {
                FdDwcMatch_ResetSbRetry(1);
                FdDwcMatch_ForceCloseAll();
                FdDwcMatch_NotifyMatchDone(1);
                return;
            }
            for (i = 1; i <= FdDwcMatch_GetCnt()->connected_count; i++) {
                if (!((1u << FdDwcMatch_GetCnt()->peer_aids[i]) & FdDwcMatch_AuxGlobalDat.suspend_ctrl->ack_mask)) {
                    a = FdDwcMatch_GetCnt();
                    b = FdDwcMatch_GetCnt();
                    c = FdDwcMatch_GetCnt();
                    status = FdDwcMatch_SendCommand(17, a->peer_profile_ids[i], b->sb_ips[i], c->sb_ports[i], 0, 0);
                    if (FdDwcMatch_HandleCmdResult(status))
                        return;
                }
            }
            ++FdDwcMatch_AuxGlobalDat.suspend_ctrl->attempts;
        }
    } else if (FdDwcMatch_GetCnt()->state == 4 || FdDwcMatch_GetCnt()->state == 3) {
        h = FdDwcMatch_AuxGlobalDat.suspend_ctrl;
        if (FdDwcMatch_GetCnt()->connected_count < h->expected_peers - 1)
            return;
        if ((!h->attempts &&
             (h = FdDwcMatch_AuxGlobalDat.suspend_ctrl,
              FD_TICKS_TO_MS_SHIFT(FdOs_GetTick(), h->start_tick) >= h->delay_ms)) ||
            (h->attempts &&
             (h = FdDwcMatch_AuxGlobalDat.suspend_ctrl,
              FD_TICKS_TO_MS_SHIFT(FdOs_GetTick(), h->sent_tick) >= (h->delay_ms >> 2)))) {
            if (FdDwcMatch_GetCnt()->search_profile_id) {
                status = FdDwcMatch_SendCancelCmd(FdDwcMatch_GetCnt()->search_profile_id);
                if (FdDwcMatch_HandleCmdResult(status))
                    return;
            }
            FdDwcMatch_SetState(19);
            for (i = 1; i <= FdDwcMatch_GetCnt()->connected_count; i++) {
                a = FdDwcMatch_GetCnt();
                b = FdDwcMatch_GetCnt();
                c = FdDwcMatch_GetCnt();
                status = FdDwcMatch_SendCommand(17, a->peer_profile_ids[i], b->sb_ips[i], c->sb_ports[i], 0, 0);
                if (FdDwcMatch_HandleCmdResult(status))
                    return;
            }
            h = FdDwcMatch_AuxGlobalDat.suspend_ctrl;
            h->sent_tick = FdOs_GetTick();
            h->attempts = 1;
        }
    }
}
