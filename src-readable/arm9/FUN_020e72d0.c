// FUN_020e72d0 - readable. matched: src/arm9/FUN_020e72d0.c
/* Advance matchmaking state when a peer handshake or synchronization step completes. */
#include "psz_arm9_final_d.h"

void FdDwcMatch_OnStepDone(u32 step)
{
    u32 payload[5];
    int count = 3;
    int notify = 0;
    int i;

    switch (step) {
    case 0:
        if (FdDwcMatch_GetCnt()->cmd_state < FdDwcMatch_GetCnt()->connected_count - 1) {
            FdDwcMatch_SetState(13);
            payload[0] = FdDwcMatch_GetCnt()->peer_profile_ids[FdDwcMatch_GetCnt()->cmd_state + 1];
            payload[1] = FdDwcMatch_GetCnt()->cmd_state + 1;
            payload[2] = FdDwcMatch_GetCnt()->peer_aids[FdDwcMatch_GetCnt()->cmd_state + 1];
            payload[3] = FdDwcMatch_GetCnt()->sb_ips[FdDwcMatch_GetCnt()->cmd_state + 1];
            payload[4] = FdDwcMatch_GetCnt()->sb_ports[FdDwcMatch_GetCnt()->cmd_state + 1];
            count = 5;
        } else {
            FdDwcMatch_GetCnt()->closed_flag = 0;
            FdDwcMatch_GetCnt()->qr2_match_flag = 0;
            FdQr2_SendStateChanged(FdDwcMatch_GetCnt()->qr2_rec);
            if (!FdDwcMatch_GetCnt()->match_type)
                FdDwcMatch_SetState(3);
            else if (FdDwcMatch_GetCnt()->match_type == 1)
                FdDwcMatch_SetState(4);
            else
                FdDwcMatch_SetState(10);
            FdDwcMatch_GetCnt()->cmd_state = 0;
            if (FdDwcMatch_GetCnt()->match_type == 2 || FdDwcMatch_GetCnt()->connected_count == FdDwcMatch_GetCnt()->peer_limit) {
                if (FdDwcMatch_GetCnt()->match_type == 2)
                    FdDwcMatch_GetCnt()->match_opt_flag = FdDwcMatch_GetCnt()->peer_profile_ids[FdDwcMatch_GetCnt()->connected_count];
                else {
                    FdDwcMatch_GetCnt()->match_opt_flag = 0;
                    FdDwcMatch_GetCnt()->peer_profile_ids[0] = FdDwcMatch_GetCnt()->my_profile_id;
                }
                FdDwcMatch_SetState(16);
                FdDwcMatch_GetCnt()->syn_ack_bitmap = 0;
                for (i = 1; i <= FdDwcMatch_GetCnt()->connected_count; i++)
                    FdDwcMatch_SendSynAck(FdDwcMatch_GetCnt()->peer_aids[i], 2);
            } else {
                payload[0] = 0;
                payload[1] = FdDwcMatch_GetCnt()->connected_count;
                payload[2] = FdDwcMatch_GetCnt()->peer_aids[FdDwcMatch_GetCnt()->connected_count];
                if (!FdDwcMatch_GetCnt()->match_type) {
                    FdDwcMatch_GetCnt()->sb_update_flag = 2;
                    FdDwcMatch_GetCnt()->sb_update_tick = FdOs_GetTick();
                } else if (FdDwcMatch_GetCnt()->match_type == 1) {
                    FdDwcMatch_FindNextFriend(1, 0, 0);
                    if (!FdDwcMatch_GetCnt()->suspend_flag && FdDwcMatch_GetCnt()->connected_count >= 2) {
                        FdDwcMatchCnt *a = FdDwcMatch_GetCnt();
                        int mask = FdDwcMatch_GetPeerBitmap(0);
                        FdDwcMatchCnt *b = FdDwcMatch_GetCnt();
                        FdDwcMatchCnt *c = FdDwcMatch_GetCnt();
                        if (a->peer_ready_bitmap != (mask & ~(1u << b->peer_aids[c->connected_count]))) {
                            FdDwcMatch_CloseAllPeers();
                            break;
                        }
                    }
                }
            }
            if (FdDwcMatch_GetCnt()->match_type != 2)
                notify = 1;
        }
        if (FdDwcMatch_GetCnt()->state == 16)
            break;
        {
            FdDwcMatchCnt *a = FdDwcMatch_GetCnt();
            FdDwcMatchCnt *b = FdDwcMatch_GetCnt();
            FdDwcMatchCnt *c = FdDwcMatch_GetCnt();
            FdDwcMatchCnt *d = FdDwcMatch_GetCnt();
            FdDwcMatchCnt *e = FdDwcMatch_GetCnt();
            FdDwcMatchCnt *f = FdDwcMatch_GetCnt();
            if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendCommand(8, a->peer_profile_ids[b->connected_count],
                                                                  c->sb_ips[d->connected_count],
                                                                  e->sb_ports[f->connected_count], payload, count)))
                return;
        }
        FdDwcMatch_GetCnt()->cmd_retry_cnt = 0;
        break;

    case 1:
        FdDwcMatch_SetState(1);
        if (FdDwcMatch_GetCnt()->match_type == 3)
            FdDwcMatch_GetCnt()->match_opt_flag = FdDwcMatch_GetCnt()->peer_profile_ids[FdDwcMatch_GetCnt()->connected_count];
        notify = 1;
        break;

    case 2:
        FdDwcMatch_SetState(1);
        if (!FdDwcMatch_GetCnt()->match_type || FdDwcMatch_GetCnt()->match_type == 1) {
            FdDwcMatch_GetCnt()->closed_flag = 1;
            FdDwcMatch_GetCnt()->qr2_match_flag = FdDwcMatch_GetCnt()->my_profile_id;
        }
        FdDwcMatch_ResetCmdRetry();
        if (FdDwcMatch_GetCnt()->connected_count <= 1)
            break;
        {
            FdDwcMatchCnt *a = FdDwcMatch_GetCnt();
            FdDwcMatchCnt *b = FdDwcMatch_GetCnt();
            FdDwcMatchCnt *c = FdDwcMatch_GetCnt();
            FdDwcMatchCnt *d = FdDwcMatch_GetCnt();
            FdDwcMatchCnt *e = FdDwcMatch_GetCnt();
            if (FdDwcMatch_HandleCmdResult(FdDwcMatch_SendCommand(9, a->peer_profile_ids[0], b->sb_ips[0], c->sb_ports[0],
                                                                  &d->peer_profile_ids[e->connected_count - 1], 1)))
                return;
        }
        break;

    case 3:
        FdDwcMatch_SetState(1);
        FdDwcMatch_ResetCmdRetry();
        FdDwcMatch_GetCnt()->match_opt_flag = 0;
        notify = 1;
        break;

    case 4:
        if (FdDwcMatch_GetCnt()->match_type != 2)
            FdDwcFriend_SetStatusString(2, FdDwcMatch_StatusMatchDat, 0);
        {
            int is_self = !FdDwcMatch_GetCnt()->match_opt_flag;
            FdDwcMatchCnt *a = FdDwcMatch_GetCnt();
            int friend_idx = FdDwcFriend_GetIndex(FdDwcMatch_GetCnt()->match_opt_flag);
            FdDwcMatchCnt *b = FdDwcMatch_GetCnt();
            FD_CALL_MATCHED_CB(a, 0, 0, is_self, 0, friend_idx, b->matched_cb_param);
        }
        if (!FdDwcMatch_GetCnt()->match_type || FdDwcMatch_GetCnt()->match_type == 1)
            FdDwcMatch_CleanupSb();
        else {
            if (FdDwcMatch_GetCnt()->sb_handle) {
                FdSb_Free(FdDwcMatch_GetCnt()->sb_handle);
                FdDwcMatch_GetCnt()->sb_handle = 0;
            }
            FdDwcMatch_Shutdown();
            if (FdDwcMatch_GetCnt()->match_type == 2) {
                FdDwcMatch_NotifyAllConnected();
                if (FdDwcMatch_CheckSbState())
                    return;
                if (FdDwcMatch_AuxGlobalDat.opt_flag_1c == 1)
                    FdDwcMatch_AuxGlobalDat.opt_flag_1d = 1;
                FdDwcMatch_SetState(10);
            } else
                FdDwcMatch_SetState(1);
            FdDwcMatch_GetCnt()->match_opt_flag = 0;
        }
        FdDwcMatch_GetCnt()->close_lock = 0;
        break;
    }

    if (notify && FdDwcMatch_GetCnt()->match_type != 3)
        FdSb_Clear(FdDwcMatch_GetCnt()->sb_handle);
}
