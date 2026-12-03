// FUN_020e91c8 - readable. matched: src/arm9/FUN_020e91c8.c
/* Transition to client-connecting state and send a matchmaking request to target host. */
#include "psz_upper_v6.h"

void DwcMatch_StartClientConnect(s32 host_pid)
{
    if (Upper6_DwcMatch_GetCtrl()->match_state == DWC_MATCH_STATE_SEARCH)
        Upper6_DwcMatch_SetState(DWC_MATCH_STATE_SYNCHRONIZING);
    else if (Upper6_DwcMatch_GetCtrl()->match_state != DWC_MATCH_STATE_SYNCHRONIZING
        && Upper6_DwcMatch_GetCtrl()->match_state != DWC_MATCH_STATE_CLIENT_WAIT)
        return;
    if (host_pid == Upper6_DwcMatch_GetCtrl()->connect_target_pid)
        Upper6_DwcMatch_GetCtrl()->connect_retry_count++;
    else {
        Upper6_DwcMatch_GetCtrl()->connect_retry_count = 0;
        Upper6_DwcMatch_GetCtrl()->connect_target_pid = host_pid;
    }
    {
        DwcMatchCtrl *ctrl = Upper6_DwcMatch_GetCtrl();
        ctrl->connect_target_ip = 0;
        ctrl->connect_target_port = 0;
    }
    if (DwcMatch_HandleNatNegError(Upper6_DwcMatch_SendMatchReq(1, host_pid)) == 0)
        Upper6_DwcMatch_GetCtrl()->new_client_aid = DWC_MATCH_AID_INVALID;
}
