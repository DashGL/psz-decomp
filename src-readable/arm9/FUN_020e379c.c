// FUN_020e379c - readable. matched: src/arm9/FUN_020e379c.c
/* Initialize the DWC matchmaking control block with GP/GT2 pointers, game credentials, custom keys, and default state. */
#include "psz_arm9_final_d.h"

void FdDwcMatch_Init(void *match_cnt, void *gp_conn, void *gt2_sock_ptr, void *gt2_cbs,
                     char *game_name, char *secret_key, void *friend_list, int friend_count)
{
    FdDwcMatch_SetCnt(match_cnt);
    FdDwcMatch_GetCnt()->gp_conn = gp_conn;
    FdDwcMatch_GetCnt()->gt2_sock_ptr = gt2_sock_ptr;
    FdDwcMatch_GetCnt()->gt2_callbacks = gt2_cbs;
    FdDwcMatch_GetCnt()->qr2_rec = 0;
    FdDwcMatch_GetCnt()->qr2_retry = 0;
    FdDwcMatch_GetCnt()->qr2_port = 0;
    FdDwcMatch_GetCnt()->sb_handle = 0;
    FdDwcMatch_SetState(0);
    FdDwcMatch_GetCnt()->req_aid_idx = 0;
    FdDwcMatch_GetCnt()->qr2_is_net_err = 0;
    FdDwcMatch_GetCnt()->qr2_state = 0;
    FdDwcMatch_GetCnt()->qr2_err = 0;
    FdDwcMatch_GetCnt()->peer_ready_bitmap = 0;
    FdDwcMatch_GetCnt()->my_profile_id = 0;
    FdDwcMatch_GetCnt()->game_name = game_name;
    FdDwcMatch_GetCnt()->secret_key = secret_key;
    FdDwcMatch_GetCnt()->friend_list = friend_list;
    FdDwcMatch_GetCnt()->friend_list_len = friend_count;
    MI_CpuFill8(FdDwcMatch_GetCnt()->keys_buf, 0, sizeof(FdDwcMatch_GetCnt()->keys_buf));
    FdDwcMatch_GetCnt()->field344 = 0;
    FdDwcMatch_GetCnt()->matched_cb = 0;
    FdDwcMatch_GetCnt()->matched_cb_param = 0;
    FdDwcMatch_GetCnt()->new_client_cb = 0;
    FdDwcMatch_GetCnt()->new_client_cb_param = 0;
    FdDwcMatch_GetCnt()->suspend_cb = 0;
    FdDwcMatch_GetCnt()->suspend_cb_param = 0;
    FdDwcMatch_GetCnt()->sb_timeout_tick = 0;
    FdDwcMatch_InitCustomKeys();
    FdDwcMatch_AuxGlobalDat.opt_flag_1c = 0;
    FdDwcMatch_AuxGlobalDat.opt_flag_1d = 0;
    FdDwcMatch_AuxGlobalDat.opt_val_1e = 0;
    FdDwcMatch_ResetState(0);
}
