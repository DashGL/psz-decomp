// FUN_020e7b60 - readable. matched: src/arm9/FUN_020e7b60.c
/* Resume matchmaking search/connect after a peer cancel, or finish abort if idle. */
#include "psz_upper_v6.h"

s32 DwcMatch_ProcessCancelResume(void)
{
    Upper6_DwcMatch_GetCtrl()->cancel_ack_flag = 0;
    Upper6_DwcMatch_GetCtrl()->pending_cancel_pid = 0;
    Upper6_DwcMatch_GetCtrl()->close_state = DWC_MATCH_CLOSE_IDLE;
    if (Upper6_DwcMatch_GetCtrl()->target_host_pid) {
        if (Upper6_DwcMatch_GetCtrl()->match_type == DWC_MATCH_TYPE_ANYBODY) {
            Upper6_DwcMatch_SetState(DWC_MATCH_STATE_WAIT_HOST);
            {
                s32 sb_err = Upper6_DwcMatch_StartSbSearch(0);
                if (DwcMatch_HandleSbError(sb_err))
                    return sb_err;
            }
        } else if (Upper6_DwcMatch_GetCtrl()->match_type == DWC_MATCH_TYPE_FRIENDS_SEARCH) {
            Upper6_DwcMatch_SetState(DWC_MATCH_STATE_CONNECTING);
            {
                s32 req_err = Upper6_DwcMatch_SendClientReq(Upper6_DwcMatch_GetCtrl()->target_host_pid, 0);
                if (Upper6_DwcMatch_DispatchSuspend(req_err))
                    return req_err;
            }
        }
    } else
        DwcMatch_FinishWithResult(1);
    return 0;
}
