// FUN_020e3bfc - readable. matched: src/arm9/FUN_020e3bfc.c
/* Start a friend-match client session targeting a specific host profile ID. */
#include "psz_upper_v6.h"

void DwcMatch_StartFriendsClient(u32 host_pid, u32 match_cb, u32 match_param, u32 new_client_cb, u32 new_client_param)
{
    DwcMatch_InitSession(DWC_MATCH_TYPE_FRIENDS_CLIENT, 0, match_cb, match_param);
    Upper6_DwcMatch_GetCtrl()->new_client_cb = new_client_cb;
    Upper6_DwcMatch_GetCtrl()->new_client_param = new_client_param;
    Upper6_DwcMatch_GetCtrl()->cancel_ack_flag = 1;
    {
        DwcMatchCtrl *ctrl_dst = Upper6_DwcMatch_GetCtrl();
        DwcMatchCtrl *ctrl_src = Upper6_DwcMatch_GetCtrl();
        ctrl_dst->pending_cancel_pid = ctrl_src->own_pid;
    }
    Upper6_DwcMatch_GetCtrl()->peer_pids[0] = host_pid;
    Upper6_DwcMatch_SetState(DWC_MATCH_STATE_CONNECTING);
    if (!Upper6_DwcMatch_GetCtrl()->sb_handle) {
        DwcMatchCtrl *ctrl_dst = Upper6_DwcMatch_GetCtrl();
        DwcMatchCtrl *ctrl_gname = Upper6_DwcMatch_GetCtrl();
        DwcMatchCtrl *ctrl_qname = Upper6_DwcMatch_GetCtrl();
        DwcMatchCtrl *ctrl_skey = Upper6_DwcMatch_GetCtrl();
        ctrl_dst->sb_handle = Upper6_Sb_New(
            ctrl_gname->game_name,
            ctrl_qname->game_name,
            ctrl_skey->secret_key,
            0,
            DWC_MATCH_SB_MAX_SERVERS,
            1,
            0,
            UPPER6_MATCH_CB_PTR(Upper6_DwcMatch_SbCallback),
            0);
    }
    if (!Upper6_DwcMatch_GetCtrl()->sb_handle) {
        if (DwcMatch_HandleSbError(5))
            return;
    }
    if (DwcMatch_HandleGpResult(DwcFriend_SetGpStatus(DWC_FRIEND_GP_STATUS_MATCH_OPEN, g_DwcMatchStatusIdle, 0)))
        return;
    if (!Upper6_DwcMatch_GetCtrl()->qr2_handle) {
        if (Upper6_DwcMatch_InitQr2Host(Upper6_DwcMatch_GetCtrl()->own_pid))
            return;
    }
    if (Upper6_DwcMatch_DispatchSuspend(Upper6_DwcMatch_SendClientReq(Upper6_DwcMatch_GetCtrl()->peer_pids[0], 0)))
        return;
}
