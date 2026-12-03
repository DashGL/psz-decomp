// FUN_020e0c50 - readable. matched: src/arm9/FUN_020e0c50.c
/* Initialize the DWC FriendsMatch control block, sub-controllers (login, friend, match, transport), and game strings. */
#include "psz_arm9_final_d.h"

void FdDwcMain_InitFriendsMatch(FdDwcFriendsMatchCnt *cnt, FdDwcUserData *user_data, u32 product_id,
                                const char *game_name, const char *secret_key, u32 send_buf_sz,
                                u32 recv_buf_sz, void *friend_list, int friend_count)
{
    u32 copy_len;
    FdDwcFriendsMatchCnt *cur;

    FdDwcMain_CntUnk = cnt;
    FdDwcErr_Clear();
    FdDwcMain_CntUnk->gt2_sock = 0;
    FdDwcMain_CntUnk->gt2_cb_connected = FD_FN_PTR(FdDwcMatch_OnGt2Connected);
    FdDwcMain_CntUnk->gt2_cb_received = FD_FN_PTR(FdDwcMain_OnGt2Received);
    FdDwcMain_CntUnk->gt2_cb_closed = FD_FN_PTR(FdDwcMain_OnGt2Closed);
    FdDwcMain_CntUnk->gt2_cb_ping = FD_FN_PTR(FdDwcMain_OnGt2Ping);
    FdDwcMain_CntUnk->gt2_send_buf_size = send_buf_sz ? send_buf_sz : 8192;
    FdDwcMain_CntUnk->gt2_recv_buf_size = recv_buf_sz ? recv_buf_sz : 8192;
    FdDwcMain_CntUnk->gp_conn = 0;
    FdDwcMain_CntUnk->user_data = user_data;
    FdDwcMain_CntUnk->state = 0;
    FdDwcMain_CntUnk->last_state = 0;
    FdDwcMain_CntUnk->aid_bitmap_idx = 0;
    FdDwcMain_CntUnk->is_host = 0;
    FdDwcMain_CntUnk->_unk64 = 0;
    FdDwcMain_CntUnk->game_name = FdDwcMain_GameNameBufUnk;
    FdDwcMain_CntUnk->secret_key = FdDwcMain_SecretKeyBufUnk;
    FdDwcMain_CntUnk->cb_login = 0;
    FdDwcMain_CntUnk->cb_login_param = 0;
    FdDwcMain_CntUnk->cb_update_servers = 0;
    FdDwcMain_CntUnk->cb_update_servers_param = 0;
    FdDwcMain_CntUnk->cb_friend_status = 0;
    FdDwcMain_CntUnk->cb_friend_status_param = 0;
    FdDwcMain_CntUnk->matched_cb = 0;
    FdDwcMain_CntUnk->matched_cb_param = 0;
    FdDwcMain_CntUnk->close_cb = 0;
    FdDwcMain_CntUnk->close_cb_param = 0;
    FdDwcMain_ClearConns();
    cur = FdDwcMain_CntUnk;
    FdDwcLogin_Init(cur->login_cnt, user_data, &cur->gp_conn, product_id, user_data->gamecode,
                    cur->profile_id_buf, FD_FN_PTR(FdDwcMain_OnLoginDone), 0);
    cur = FdDwcMain_CntUnk;
    FdDwcFriend_Init(cur->friend_cnt, &cur->gp_conn, cur->profile_id_buf, friend_list, friend_count);
    cur = FdDwcMain_CntUnk;
    FdDwcMatch_Init(cur->match_cnt, &cur->gp_conn, &cur->gt2_sock, &cur->gt2_cb_connected,
                    FdDwcMain_GameNameBufUnk, FdDwcMain_SecretKeyBufUnk, friend_list, friend_count);
    FdDwcTrans_Init(FdDwcMain_CntUnk->transport_cnt);
    if (FdCrt_StrLen(game_name) < 256)
        copy_len = FdCrt_StrLen(game_name);
    else
        copy_len = 255;
    MI_CpuCopy8(game_name, FdDwcMain_GameNameBufUnk, copy_len);
    FdDwcMain_GameNameBufUnk[copy_len] = 0;
    if (FdCrt_StrLen(secret_key) < 256)
        copy_len = FdCrt_StrLen(secret_key);
    else
        copy_len = 255;
    MI_CpuCopy8(secret_key, FdDwcMain_SecretKeyBufUnk, copy_len);
    FdDwcMain_SecretKeyBufUnk[copy_len] = 0;
}
