// FUN_020e5138 - readable. matched: src/arm9/FUN_020e5138.c
/* Reset DWC matchmaking control fields, timers, and peer tables according to reset mode (0=full, 1=retry, 2=post-match). */
#include "psz_arm9_final_d.h"

void FdDwcMatch_ResetState(int mode)
{
    FdDwcMatchCnt *cnt;

    FdDwcMatch_GetCnt()->retry_cnt = 0;
    FdDwcMatch_GetCnt()->nn_retry_cnt = 0;
    cnt = FdDwcMatch_GetCnt();
    cnt->nn_cookie_rand = FdDwcUtil_Rand(0x10000);
    FdDwcMatch_GetCnt()->nn_last_cookie = 0;
    cnt = FdDwcMatch_GetCnt();
    cnt->nn_start_tick = 0;
    cnt = FdDwcMatch_GetCnt();
    cnt->gt2_wait_tick = 0;
    FdDwcMatch_GetCnt()->cmd_state = 0;
    FdDwcMatch_GetCnt()->close_lock = 0;
    FdDwcMatch_GetCnt()->resv_retry_cnt = 0;
    FdDwcMatch_GetCnt()->flag1ab = 0;
    FdDwcMatch_GetCnt()->flag1ac = 0;
    FdDwcMatch_GetCnt()->flag1a7 = 0;
    FdDwcMatch_GetCnt()->flag1a8 = 0;
    FdDwcMatch_GetCnt()->field1b2 = 0;
    FdDwcMatch_GetCnt()->field1b4 = 0;
    FdDwcMatch_GetCnt()->field1b8 = 0;
    cnt = FdDwcMatch_GetCnt();
    cnt->syn_timeout_tick = 0;
    cnt = FdDwcMatch_GetCnt();
    cnt->close_wait_tick = 0;
    FD_CLR32(&FdDwcMatch_GetCnt()->cmd_id, 0x98);
    if (mode == 2) {
        cnt = FdDwcMatch_GetCnt();
        cnt->cur_peer_slot = FdDwcMatch_GetCnt()->connected_count;
        if (FdDwcMatch_GetCnt()->match_type == 3)
            FdDwcMatch_SetState(1);
        else if (FdDwcMatch_GetCnt()->match_type == 2)
            FdDwcMatch_SetState(10);
        return;
    }
    FdDwcMatch_GetCnt()->connected_count = 0;
    FdDwcMatch_GetCnt()->max_peers = 0;
    FdDwcMatch_GetCnt()->cur_peer_slot = 0;
    FdDwcMatch_GetCnt()->closed_flag = 0;
    FdDwcMatch_GetCnt()->qr2_match_flag = 0;
    FdDwcMatch_GetCnt()->sb_update_flag = 0;
    FdDwcMatch_GetCnt()->syn_ack_flag = 0;
    FdDwcMatch_GetCnt()->rtt_half = 0;
    FdDwcMatch_GetCnt()->resv_wait_flag = 0;
    cnt = FdDwcMatch_GetCnt();
    cnt->resv_wait_tick = 0;
    FdDwcMatch_GetCnt()->resv_delay_ms = 0;
    cnt = FdDwcMatch_GetCnt();
    cnt->resv_delay_tick = 0;
    FdDwcMatch_GetCnt()->syn_ack_bitmap = 0;
    FdDwcMatch_GetCnt()->search_profile_id = 0;
    FdDwcMatch_GetCnt()->host_profile_id = 0;
    FdDwcMatch_GetCnt()->field2f0 = 0;
    FdDwcMain_ClearAllConns();
    FD_CLR32(FdDwcMatch_GetCnt()->sb_ips, sizeof(FdDwcMatch_GetCnt()->sb_ips));
    FD_CLR16(FdDwcMatch_GetCnt()->sb_ports, sizeof(FdDwcMatch_GetCnt()->sb_ports));
    FD_CLR32(FdDwcMatch_GetCnt()->peer_profile_ids, sizeof(FdDwcMatch_GetCnt()->peer_profile_ids));
    FD_CLR32(&FdDwcMatch_GetCnt()->nn_is_client, 12);
    FD_CLR32(FdDwcMatch_GetCnt()->peer_ips, sizeof(FdDwcMatch_GetCnt()->peer_ips));
    FD_CLR16(FdDwcMatch_GetCnt()->peer_ports, sizeof(FdDwcMatch_GetCnt()->peer_ports));
    MI_CpuFill8(FdDwcMatch_GetCnt()->peer_aids, 0, sizeof(FdDwcMatch_GetCnt()->peer_aids));
    FD_CLR32(FdDwcMatch_GetCnt()->match_info_buf, sizeof(FdDwcMatch_GetCnt()->match_info_buf));
    if (mode == 1) {
        if (FdDwcMatch_GetCnt()->match_type == 0)
            FdDwcMatch_SetState(3);
        else if (FdDwcMatch_GetCnt()->match_type == 1)
            FdDwcMatch_SetState(4);
        return;
    }
    FdDwcMatch_GetCnt()->match_type = 0;
    FdDwcMatch_GetCnt()->peer_limit = 0;
    FdDwcMatch_GetCnt()->qr2_num_entry = 0;
    FdDwcMatch_GetCnt()->match_opt_flag = 0;
    FdDwcMatch_GetCnt()->suspend_flag = 0;
    FdDwcMatch_GetCnt()->matched_cb_pending = 0;
    FdDwcMatch_GetCnt()->syn_retry_cnt = 0;
    cnt = FdDwcMatch_GetCnt();
    cnt->syn_send_tick = 0;
    FdDwcMatch_GetCnt()->eval_cb = 0;
    FdDwcMatch_GetCnt()->eval_cb_param = 0;
}
