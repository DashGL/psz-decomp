// FUN_020e3b70 - readable. matched: src/arm9/FUN_020e3b70.c
/* Start a friend-match host session, publish host status, and initialize QR2. */
#include "psz_upper_v6.h"

void DwcMatch_StartFriendsHost(s32 max_clients, s32 match_cb, s32 match_param, s32 new_client_cb, s32 new_client_param)
{
    DwcMatchCtrl *ctrl;
    DwcMatch_InitSession(DWC_MATCH_TYPE_FRIENDS_HOST, max_clients, match_cb, match_param);
    Upper6_DwcMatch_GetCtrl()->new_client_cb = new_client_cb;
    Upper6_DwcMatch_GetCtrl()->new_client_param = new_client_param;
    ctrl = Upper6_DwcMatch_GetCtrl();
    ctrl->peer_pids[0] = Upper6_DwcMatch_GetCtrl()->own_pid;
    Upper6_DwcMatch_GetCtrl()->aid_bitmap = 1;
    Upper6_DwcMatch_GetCtrl()->active_client_count = 0;
    g_DwcMatchGlobals.eval_reset = 0;
    Upper6_DwcMatch_SetState(DWC_MATCH_STATE_HOST_WAITING);
    if (DwcMatch_HandleGpResult(DwcMatch_UpdateHostStatus()) == 0
        && Upper6_DwcMatch_GetCtrl()->qr2_handle == 0)
        Upper6_DwcMatch_InitQr2Host(Upper6_DwcMatch_GetCtrl()->own_pid);
}
