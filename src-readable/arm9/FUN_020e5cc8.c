// FUN_020e5cc8 - readable. matched: src/arm9/FUN_020e5cc8.c
/* Dispatch an incoming matchmaking control command from a peer or host. */
#include "psz_arm9_final_d.h"

int FdDwcMatch_HandleCommand(int cmd_type, u32 profile_id, u32 ip, u16 port, u32 *payload, int payload_len)
{
    u32 resp_buf[65], peer_pid;
    FdDwcSockAddr sock_addr;
    u8 reply_cmd;
    int server_obj, idx, i;
    int resp_len = 0;

    if (!FdDwcMatch_GetCnt() || !FdDwcMatch_GetCnt()->state)
        return 1;
    if (FdDwcMain_GetState() == 5 && FdDwcMatch_GetCnt()->state == 1 &&
        profile_id == FdDwcMatch_GetCnt()->peer_profile_ids[0])
        FdDwcMatch_ResetCmdRetry();

    switch (cmd_type) {
    case 1:
    case 11:
        if (FdDwcMatch_GetCnt()->match_type) {
            ip = payload[1];
            port = payload[2] & 0xffff;
        }
        reply_cmd = FdDwcMatch_EvalResvRequest(profile_id, ip, port, payload[0], (cmd_type == 11) ? 1 : 0);
        if (reply_cmd == 2) {
            FdDwcMatch_GetCnt()->peer_ready_bitmap = 0;
            if (FdDwcMatch_HandleCmdResult(FdDwcMatch_AcceptResvPeer(profile_id, ip, port)))
                return 0;
            if (FdDwcMatch_GetCnt()->match_type == 2 && FdDwcMatch_GetCnt()->eval_cb)
                FD_CALL_EVAL_CB(FdDwcMatch_GetCnt(), FdDwcFriend_GetIndex(profile_id), FdDwcMatch_GetCnt()->eval_cb_param);
            resp_buf[0] = FdDwcMatch_GetCnt()->cur_peer_slot;
            for (resp_len = 1; resp_len <= FdDwcMatch_GetCnt()->cur_peer_slot; resp_len++)
                resp_buf[resp_len] = FdDwcMatch_GetCnt()->peer_profile_ids[resp_len];
            resp_buf[resp_len++] = FdDwcMatch_GetCnt()->qr2_retry;
            resp_buf[resp_len++] = FdDwcMatch_GetCnt()->qr2_port;
            FdDwcMatch_SetState(11);
        } else if (reply_cmd == 3 && FdDwcMatch_GetCnt()->peer_limit) {
            if (FdDwcMatch_GetCnt()->cur_peer_slot == FdDwcMatch_GetCnt()->peer_limit &&
                FdDwcMatch_GetCnt()->match_type == 2) {
                resp_buf[0] = 16;
                resp_len = 1;
            }
        }
        if (reply_cmd != 0xff) {
            if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendCommand(reply_cmd, profile_id, ip, port, resp_buf, resp_len)))
                return 0;
        }
        break;
    case 2:
        if (FdDwcMatch_GetCnt()->state == 4 && profile_id == FdDwcMatch_GetCnt()->search_profile_id) {
            FdDwcMatch_GetCnt()->host_profile_id = 0;
            FdDwcMatch_GetCnt()->flag1a7 = 0;
            FdDwcMatch_GetCnt()->resv_delay_ms = 0;
            FdDwcMatch_GetCnt()->resv_wait_flag = 0;
            FdDwcMatch_GetCnt()->sb_ips[0] = *(payload + *payload + 1);
            FdDwcMatch_GetCnt()->sb_ports[0] = *(payload + *payload + 2);
            FdDwcMatch_GetCnt()->field1b8 = *(payload + *payload + 1);
            FdDwcMatch_GetCnt()->field1b4 = *(payload + *payload + 2);
            if (FdDwcMatch_GetCnt()->match_type == 1) {
                if (FdDwcMatch_CheckFriendList(payload + 1, payload[0])) {
                    if (FdDwcMatch_GetCnt()->connected_count)
                        FdDwcMatch_AddResvPeer(profile_id, payload);
                } else {
                    if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendCancelCmd(profile_id)))
                        return 0;
                    if (FdDwcMatch_HandleCmdResult(FdDwcMatch_FindNextFriend(0, 0, profile_id)))
                        return 0;
                    break;
                }
            }
            if (!FdDwcMatch_GetCnt()->match_type) {
                if (FdDwcMatch_GetCnt()->connected_count) {
                    FdDwcMatch_AddResvPeer(profile_id, payload);
                    if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendResvOk()))
                        return 0;
                }
                FdDwcMatch_SetState(6);
                if (FdDwcMatch_HandleNatNegErr(FdDwcMatch_StartNatNegOrDirect(0, 0, FdSb_GetServer(FdDwcMatch_GetCnt()->sb_handle, 0))))
                    return 0;
            } else {
                FdDwcMatch_SetState(5);
                if (FdDwcMatch_HandleSbErr(FdDwcMatch_UpdateServerList(profile_id)))
                    return 0;
            }
        }
        break;
    case 3:
        if (FdDwcMatch_GetCnt()->state == 4 && profile_id == FdDwcMatch_GetCnt()->search_profile_id) {
            if (payload_len > 0 && payload[0] == 16) {
                FdDwcMatch_SetError(13, 0);
                return 0;
            }
            return FdDwcMatch_StartResvNext(FdDwcMatch_GetCnt()->search_profile_id);
        }
        break;
    case 4:
        if (FdDwcMatch_GetCnt()->state == 4 && profile_id == FdDwcMatch_GetCnt()->search_profile_id) {
            FdDwcMatch_GetCnt()->resv_delay_tick = FdOs_GetTick();
            if ((FdDwcMatch_GetCnt()->host_profile_id && FdDwcMatch_GetCnt()->flag1a7 < 16) ||
                FdDwcMatch_GetCnt()->match_type == 3) {
                FdDwcMatch_GetCnt()->resv_wait_flag = 1;
                FdDwcMatch_GetCnt()->resv_wait_tick = FdOs_GetTick();
                if (FdDwcMatch_GetCnt()->match_type != 3)
                    FdDwcMatch_GetCnt()->flag1a7++;
            } else {
                FdDwcMatch_GetCnt()->host_profile_id = 0;
                FdDwcMatch_GetCnt()->flag1a7 = 0;
                if (!FdDwcMatch_GetCnt()->match_type) {
                    FdDwcMatch_SetState(3);
                    FdDwcMatch_GetCnt()->sb_update_flag = 1;
                    FdDwcMatch_GetCnt()->sb_update_tick = FdOs_GetTick();
                } else if (FdDwcMatch_GetCnt()->match_type == 1)
                    FdDwcMatch_FindNextFriend(1, 0, 0);
            }
        }
        break;
    case 5:
        if (FdDwcMatch_GetCnt()->closed_flag && profile_id == FdDwcMatch_GetCnt()->qr2_match_flag) {
            if (FdDwcMatch_GetCnt()->match_type == 2 && FdDwcMatch_GetCnt()->connected_count == 1 &&
                profile_id == FdDwcMatch_GetCnt()->peer_profile_ids[1])
                FdGt2_CloseAllConns(*FdDwcMatch_GetCnt()->gt2_sock_ptr);
            if (!FdDwcMatch_CancelPeer(profile_id))
                return 0;
        }
        break;
    case 6:
        {
            u16 remote_port;
            resp_len = payload[0];
            remote_port = payload[1];
            if (FdDwcMatch_GetCnt()->state == 1)
                FdDwcMatch_SetState(6);
            else {
                if (FdDwcMatch_GetCnt()->state != 6 && FdDwcMatch_GetCnt()->state != 11)
                    break;
                if (profile_id != FdDwcMatch_GetCnt()->qr2_match_flag)
                    break;
            }
            FdDwcMatch_GetCnt()->cmd_id = 0xff;
            if (profile_id != FdDwcMatch_GetCnt()->peer_profile_ids[FdDwcMatch_GetCnt()->connected_count + 1])
                FdDwcMatch_GetCnt()->peer_profile_ids[FdDwcMatch_GetCnt()->connected_count + 1] = profile_id;
            sock_addr.address = resp_len;
            sock_addr.port = FD_HTONS_S32(remote_port);
            FdDwcMatch_GetCnt()->nn_is_client = 1;
            server_obj = FdGt2_GetLocalIp(*FdDwcMatch_GetCnt()->gt2_sock_ptr);
            FdDwcMatch_OnNatNegResult(0, server_obj, &sock_addr, &FdDwcMatch_GetCnt()->nn_is_client);
            {
                FdDwcMatchCnt *mc = FdDwcMatch_GetCnt();
                FD_ZERO_GT2_WAIT_TICK(mc);
            }
        }
        break;
    case 7:
        if (FdDwcMatch_GetCnt()->state == 1 && profile_id == FdDwcMatch_GetCnt()->peer_profile_ids[0]) {
            u8 aid;
            peer_pid = payload[0];
            aid = payload[1];
            if (FdDwcMatch_GetCnt()->match_type == 1 && !FdDwcMatch_GetCnt()->suspend_flag) {
                resp_buf[0] = FdDwcMatch_IsAllowedFriend(peer_pid);
                if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendCommand(32, profile_id, ip, port, resp_buf, 1)))
                    return 0;
            }
            FdDwcMatch_GetCnt()->peer_profile_ids[FdDwcMatch_GetCnt()->cur_peer_slot + 1] = peer_pid;
            FdDwcMatch_GetCnt()->peer_aids[FdDwcMatch_GetCnt()->cur_peer_slot + 1] = aid;
            FdQr2_SendStateChanged(FdDwcMatch_GetCnt()->qr2_rec);
            if (FdDwcMatch_GetCnt()->eval_cb)
                FD_CALL_EVAL_CB(FdDwcMatch_GetCnt(), FdDwcFriend_GetIndex(peer_pid), FdDwcMatch_GetCnt()->eval_cb_param);
        }
        break;
    case 8:
        if (FdDwcMatch_GetCnt()->state == 1 && profile_id == FdDwcMatch_GetCnt()->peer_profile_ids[0]) {
            peer_pid = payload[0];
            if (!peer_pid) {
                int slot = payload[1];
                int aid = payload[2];
                FD_MATCH_AID_AT_IDX(slot, FdDwcMatch_GetCnt()) = aid;
                FdDwcMatch_GetCnt()->peer_profile_ids[slot] = FdDwcMatch_GetCnt()->my_profile_id;
                FdDwcMatch_OnStepDone(3);
            } else {
                int raw_aid = payload[2];
                int off4;
                u8 aid;
                idx = payload[1];
                aid = raw_aid;
                off4 = idx * 4;
                if (peer_pid == FD_MATCH_PID_AT_OFF(FdDwcMatch_GetCnt(), off4) &&
                    idx == FdDwcMatch_GetCnt()->connected_count - 1) {
                    if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendCommand(9, profile_id, FdDwcMatch_GetCnt()->sb_ips[0], FdDwcMatch_GetCnt()->sb_ports[0], &peer_pid, 1)))
                        return 0;
                } else {
                    FD_MATCH_PID_AT_OFF(FdDwcMatch_GetCnt(), off4) = peer_pid;
                    FD_MATCH_AID_AT_IDX(idx, FdDwcMatch_GetCnt()) = aid;
                    FD_MATCH_SBIP_AT_OFF(FdDwcMatch_GetCnt(), off4) = payload[3];
                    FdDwcMatch_GetCnt()->sb_ports[idx] = payload[4];
                    FdDwcMatch_GetCnt()->field1b8 = payload[3];
                    FdDwcMatch_GetCnt()->field1b4 = payload[4];
                    FdDwcMatch_SetState(5);
                    if (FdDwcMatch_HandleSbErr(FdDwcMatch_UpdateServerList(peer_pid)))
                        return 0;
                    FdDwcMatch_GetCnt()->resv_delay_ms = 0;
                    FdDwcMatch_GetCnt()->resv_wait_flag = 0;
                }
            }
        }
        break;
    case 9:
        if (FdDwcMatch_GetCnt()->state == 13) {
            if (payload[0] == FdDwcMatch_GetCnt()->peer_profile_ids[FdDwcMatch_GetCnt()->cmd_state + 1]) {
                FdDwcMatch_GetCnt()->cmd_state++;
                FdDwcMatch_OnStepDone(0);
            }
        }
        break;
    case 10:
        if (FdDwcMatch_GetCnt()->state == 1 || FdDwcMatch_GetCnt()->state == 18) {
            if (!FdDwcMatch_GetCnt()->match_type || FdDwcMatch_CheckFriendList(payload + 1, payload[0])) {
                FdDwcMatch_GetCnt()->host_profile_id = payload[1];
                FdDwcMatch_GetCnt()->flag1a7 = 0;
            } else
                FdDwcMatch_GetCnt()->host_profile_id = 0;
            if (FdDwcMatch_GetCnt()->connected_count)
                FdGt2_CloseAllConns(*FdDwcMatch_GetCnt()->gt2_sock_ptr);
            else {
                if (FdDwcMatch_FinishCloseWait())
                    return 0;
            }
        }
        break;
    case 12:
        if (profile_id == FdDwcMatch_GetCnt()->peer_profile_ids[0]) {
            if (!FdDwcMatch_GetCnt()->match_type || FdDwcMatch_GetCnt()->match_type == 1) {
                if (!FdDwcMatch_FailConnect(profile_id))
                    return 0;
            } else if (FdDwcMatch_GetCnt()->match_type == 3) {
                FdDwcMatch_GetCnt()->match_opt_flag = profile_id;
                FdDwcMatch_ForceCloseAll();
                FdDwcMatch_NotifyMatchDone(0);
            }
        }
        break;
    case 13:
    case 14:
    case 15:
        if (!FdDwcMatch_HandleCloseCmd(profile_id, cmd_type, payload[0]))
            return 0;
        break;
    case 16:
        if (profile_id != FdDwcMatch_GetCnt()->peer_profile_ids[0])
            return 1;
        for (i = 0; i < payload_len; i++) {
            resp_len = FdDwcMatch_FindAidByPid(payload[i], 0);
            if (resp_len != 0xff)
                FdDwcMain_SetAidDead(resp_len);
        }
        break;
    case 17:
        {
            FdDwcSuspendCtrl *suspend = FdDwcMatch_AuxGlobalDat.suspend_ctrl;
            if (suspend && suspend->active &&
                FD_TICKS_TO_MS_SHIFT(FdOs_GetTick(), suspend->start_tick) >= suspend->delay_ms)
                resp_buf[0] = 1;
            else
                resp_buf[0] = 0;
            if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendCommand(18, profile_id, ip, port, resp_buf, 1)))
                return 0;
        }
        break;
    case 18:
        if (FdDwcMatch_GetCnt()->state == 19) {
            u32 aid = FdDwcMatch_FindAidByPid(profile_id, 0);
            if (aid != 0xff) {
                FdDwcMatch_AuxGlobalDat.suspend_ctrl->ack_mask |= (1u << aid);
                if (payload[0])
                    FdDwcMatch_AuxGlobalDat.suspend_ctrl->desired_mask |= (1u << aid);
            }
        }
        break;
    case 19:
        FdDwcMatch_SetError(12, 0);
        return 0;
    case 32:
        if (FdDwcMatch_GetCnt()->match_type == 1 && !FdDwcMatch_GetCnt()->suspend_flag) {
            for (i = 1; i <= FdDwcMatch_GetCnt()->connected_count; i++) {
                if (profile_id == FdDwcMatch_GetCnt()->peer_profile_ids[i]) {
                    if (!payload[0]) {
                        if (FdDwcMatch_GetCnt()->state == 11 || FdDwcMatch_GetCnt()->state == 12) {
                            if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendCancelToPeers()))
                                return 0;
                        }
                        if (FdDwcMatch_GetCnt()->nn_cookie) {
                            FdNatNeg_RemoveByCookie(FdDwcMatch_GetCnt()->nn_cookie);
                            FdDwcMatch_GetCnt()->nn_cookie = 0;
                        }
                        FdDwcMatch_CloseAllPeers();
                    } else {
                        FdDwcMatchCnt *mc = FdDwcMatch_GetCnt();
                        mc->peer_ready_bitmap |= (1u << FdDwcMatch_FindAidByPid(profile_id, 0));
                    }
                    break;
                }
            }
        }
        break;
    case 64:
        for (i = 1; i <= FdDwcMatch_GetCnt()->connected_count; i++) {
            if (profile_id == FdDwcMatch_GetCnt()->peer_profile_ids[i]) {
                if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendCommand(65, profile_id, ip, port, 0, 0)))
                    return 0;
                break;
            }
        }
        break;
    case 65:
        break;
    }
    return 1;
}
