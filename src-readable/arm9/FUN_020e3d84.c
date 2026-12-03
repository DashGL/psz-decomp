// FUN_020e3d84 - readable. matched: src/arm9/FUN_020e3d84.c
/* Pump the DWC matchmaking state machine: handle state timeouts, command retries, SB/QR2/NatNeg/GT2 thinking, and suspend. */
#include "psz_arm9_final_d.h"

void FdDwcMatch_Process(int active)
{
    FdDwcMatchCnt *a, *b, *c, *d, *e;
    u64 now, elapsed;
    u32 timeout;

    if (!FdDwcMatch_GetCnt() || FdDwcErr_IsError())
        return;
    if (!active) {
        if (FdDwcMatch_GetCnt()->qr2_rec)
            FdQr2_Think(FdDwcMatch_GetCnt()->qr2_rec);
        if (FdDwcMatch_GetCnt()->gt2_sock_ptr)
            FdGt2_Think(*FdDwcMatch_GetCnt()->gt2_sock_ptr);
        return;
    }
    if (!FdDwcMatch_GetCnt()->state)
        return;
    switch (FdDwcMatch_GetCnt()->state) {
    case 4:
        if (FdDwcMatch_GetCnt()->resv_delay_ms) {
            now = FdOs_GetTick();
            a = FdDwcMatch_GetCnt();
            b = FdDwcMatch_GetCnt();
            elapsed = FD_TICKS_TO_MS(now, a->resv_delay_tick);
            if (elapsed > b->resv_delay_ms) {
                FdDwcMatch_GetCnt()->resv_delay_ms = 0;
                if (FdDwcMatch_GetCnt()->match_type == 3) {
                    FdDwcMatch_GetCnt()->resv_retry_cnt++;
                    if (FdDwcMatch_GetCnt()->resv_retry_cnt > 5) {
                        FdDwcMatch_SetError(6, FD_AS_INT(0xfffec5d2));
                        return;
                    }
                    if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendResvCmd(FdDwcMatch_GetCnt()->peer_profile_ids[0], 0)))
                        return;
                } else if (!FdDwcMatch_StartResvNext(0)) {
                    return;
                }
            }
        }
        if (FdDwcMatch_GetCnt()->resv_wait_flag) {
            timeout = 3000 * FdDwcMatch_GetCnt()->connected_count + 3000;
            now = FdOs_GetTick();
            a = FdDwcMatch_GetCnt();
            if (FD_TICKS_TO_MS(now, a->resv_wait_tick) >= timeout) {
                if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendResvCmd(FdDwcMatch_GetCnt()->peer_profile_ids[0], 0)))
                    return;
            }
        }
        break;
    case 2:
    case 3:
    case 5:
        if (FdDwcMatch_GetCnt()->sb_update_flag > 0) {
            if (FdDwcMatch_GetCnt()->state == 3)
                timeout = 3000 * FdDwcMatch_GetCnt()->connected_count + 3000;
            else
                timeout = FdDwcMatch_GetCnt()->sb_update_flag == 1 ? 1000 : 3000;
            now = FdOs_GetTick();
            a = FdDwcMatch_GetCnt();
            if (FD_TICKS_TO_MS(now, a->sb_update_tick) > timeout) {
                if (FdDwcMatch_HandleSbErr(FdDwcMatch_UpdateServerList(FdDwcMatch_GetCnt()->search_profile_id)))
                    return;
                FdDwcMatch_GetCnt()->sb_update_flag = 0;
            }
        }
        break;
    case 7:
        a = FdDwcMatch_GetCnt();
        if (a->gt2_wait_tick) {
            now = FdOs_GetTick();
            a = FdDwcMatch_GetCnt();
            if (FD_TICKS_TO_MS(now, a->gt2_wait_tick) > 25000) {
                a = FdDwcMatch_GetCnt();
                FD_ZERO_GT2_WAIT_TICK(a);
                if (!FdDwcMatch_FailConnect(FdDwcMatch_GetCnt()->peer_profile_ids[0]))
                    return;
            }
        } else if (FdDwcMatch_GetCnt()->cmd_id == 6) {
            now = FdOs_GetTick();
            a = FdDwcMatch_GetCnt();
            if (FD_TICKS_TO_MS(now, a->cmd_send_tick) > 6000) {
                FdDwcMatch_GetCnt()->cmd_retry_cnt++;
                if (FdDwcMatch_GetCnt()->cmd_retry_cnt > 5) {
                    FdDwcMatch_ResetCmd();
                    if (!FdDwcMatch_FailConnect(FdDwcMatch_GetCnt()->peer_profile_ids[0]))
                        return;
                } else {
                    a = FdDwcMatch_GetCnt();
                    b = FdDwcMatch_GetCnt();
                    c = FdDwcMatch_GetCnt();
                    d = FdDwcMatch_GetCnt();
                    e = FdDwcMatch_GetCnt();
                    if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendCommand(6, a->cmd_profile_id, b->cmd_ip, c->cmd_port, d->cmd_data, e->cmd_len)))
                        return;
                }
            }
        }
        break;
    case 11:
        if (FdDwcMatch_GetCnt()->cmd_id == 2) {
            if ((FdDwcMatch_GetCnt()->match_type == 0 &&
                 (now = FdOs_GetTick(), a = FdDwcMatch_GetCnt(), FD_TICKS_TO_MS(now, a->cmd_send_tick) > 6000)) ||
                (FdDwcMatch_GetCnt()->match_type &&
                 (now = FdOs_GetTick(), a = FdDwcMatch_GetCnt(), FD_TICKS_TO_MS(now, a->cmd_send_tick) > 19000))) {
                FdDwcMatch_ResetCmd();
                a = FdDwcMatch_GetCnt();
                b = FdDwcMatch_GetCnt();
                if (!FdDwcMatch_CancelPeer(a->peer_profile_ids[b->connected_count + 1]))
                    return;
            }
        }
        break;
    case 13:
        if (FdDwcMatch_GetCnt()->cmd_id == 8) {
            now = FdOs_GetTick();
            a = FdDwcMatch_GetCnt();
            if (FD_TICKS_TO_MS(now, a->cmd_send_tick) > 30000) {
                FdDwcMatch_GetCnt()->cmd_retry_cnt++;
                if (FdDwcMatch_GetCnt()->cmd_retry_cnt) {
                    FdDwcMatch_ResetCmd();
                    if (FdDwcMatch_GetCnt()->match_type == 2) {
                        a = FdDwcMatch_GetCnt();
                        b = FdDwcMatch_GetCnt();
                        if (!FdDwcMatch_CancelPeer(a->peer_profile_ids[b->connected_count]))
                            return;
                    } else
                        FdDwcMatch_CloseAllPeers();
                } else {
                    a = FdDwcMatch_GetCnt();
                    b = FdDwcMatch_GetCnt();
                    c = FdDwcMatch_GetCnt();
                    d = FdDwcMatch_GetCnt();
                    e = FdDwcMatch_GetCnt();
                    if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendCommand(8, a->cmd_profile_id, b->cmd_ip, c->cmd_port, d->cmd_data, e->cmd_len)))
                        return;
                }
            }
        }
        break;
    case 1:
        if (FdDwcMain_GetState() == 5) {
            now = FdOs_GetTick();
            a = FdDwcMatch_GetCnt();
            if (FD_TICKS_TO_MS(now, a->syn_send_tick) > 30000) {
                if (FdDwcMatch_GetCnt()->syn_retry_cnt >= 5) {
                    if (!FdDwcMatch_FailConnect(FdDwcMatch_GetCnt()->peer_profile_ids[0]))
                        return;
                } else {
                    a = FdDwcMatch_GetCnt();
                    b = FdDwcMatch_GetCnt();
                    c = FdDwcMatch_GetCnt();
                    if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendCommand(64, a->peer_profile_ids[0], b->sb_ips[0], c->sb_ports[0], 0, 0)))
                        return;
                    FdDwcMatch_GetCnt()->syn_retry_cnt++;
                    a = FdDwcMatch_GetCnt();
                    now = FdOs_GetTick();
                    now += 0xffffffffff403b3aULL;
                    a->syn_send_tick = now;
                }
            }
        }
        break;
    }
    if (FdDwcMatch_GetCnt()->state == 11 || FdDwcMatch_GetCnt()->state == 6) {
        a = FdDwcMatch_GetCnt();
        if (a->nn_start_tick) {
            now = FdOs_GetTick();
            a = FdDwcMatch_GetCnt();
            if (FD_TICKS_TO_MS(now, a->nn_start_tick) > 10000) {
                a = FdDwcMatch_GetCnt();
                FdDwcMatch_OnNatNegResult(1, 0, 0, &a->nn_is_client);
            }
        }
    }
    if (FdDwcMatch_GetCnt()->sb_handle) {
        FdDwcMatch_AuxGlobalUnk.sb_in_think = 0;
        FdDwcMatch_AuxGlobalUnk.sb_free_flag = 0;
        FdSb_Think(FdDwcMatch_GetCnt()->sb_handle);
        if (FdDwcMatch_AuxGlobalUnk.sb_free_flag) {
            FdSb_Free(FdDwcMatch_GetCnt()->sb_handle);
            FdDwcMatch_GetCnt()->sb_handle = 0;
        }
        if (FdDwcMatch_GetCnt()->sb_handle && FdSb_GetState(FdDwcMatch_GetCnt()->sb_handle)) {
            a = FdDwcMatch_GetCnt();
            if (a->sb_timeout_tick) {
                now = FdOs_GetTick();
                a = FdDwcMatch_GetCnt();
                if (now > a->sb_timeout_tick)
                    FdDwcMatch_SetError(6, FD_AS_INT(0xfffeb3ee));
            }
        }
    }
    FdDwcMatch_ThinkQr2(FdDwcMatch_GetCnt()->qr2_rec);
    FdDwcMatch_AuxGlobalUnk.nn_cancel_flag = 0;
    FdDwcMatch_AuxGlobalUnk.nn_in_think = 1;
    FdNatNeg_Think();
    FdDwcMatch_AuxGlobalUnk.nn_in_think = 0;
    if (FdDwcMatch_AuxGlobalUnk.nn_cancel_flag == 1) {
        FdDwcMatch_AuxGlobalUnk.nn_cancel_flag = 0;
        FdNatNeg_CancelAll();
    }
    if (FdDwcMatch_GetCnt()->gt2_sock_ptr)
        FdGt2_Think(*FdDwcMatch_GetCnt()->gt2_sock_ptr);
    if (FdDwcMatch_GetCnt()->state == 18) {
        now = FdOs_GetTick();
        a = FdDwcMatch_GetCnt();
        if (FD_TICKS_TO_MS(now, a->close_wait_tick) > 3000 && FdDwcMatch_FinishCloseWait())
            return;
    }
    if (!FdDwcMatch_ProcessCmdQueue())
        return;
    if (!FdDwcMatch_ProcessNatNeg())
        return;
    FdDwcMatch_ProcessClosing();
    if (FdDwcMatch_GetCnt()->matched_cb_pending && FdDwcMatch_GetCnt()->state == 10) {
        a = FdDwcMatch_GetCnt();
        b = FdDwcMatch_GetCnt();
        a->peer_limit = b->connected_count;
        FdDwcMatch_NotifyAllConnected();
        FdDwcMatch_GetCnt()->matched_cb_pending = 0;
        if (FdDwcMatch_GetCnt()->suspend_cb) {
            a = FdDwcMatch_GetCnt();
            b = FdDwcMatch_GetCnt();
            a->suspend_cb(b->suspend_cb_param);
        }
    }
}
