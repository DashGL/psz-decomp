// FUN_020e6f24 - readable. matched: src/arm9/FUN_020e6f24.c
/* Clear pending cancel targets, record resume tick, and restart matchmaking by mode. */
#include "psz_upper_v6.h"

s32 DwcMatch_ResumeAfterCancel(s32 cancel_reason)
{
    DwcMatchCtrl *ctrl;
    Upper6_DwcMatch_GetCtrl()->target_host_pid = 0;
    Upper6_DwcMatch_GetCtrl()->suspend_pid = 0;
    Upper6_DwcMatch_GetCtrl()->cancel_pending = 0;
    ctrl = Upper6_DwcMatch_GetCtrl();
    ctrl->resume_tick = Upper6_OsGetTick();
    if (Upper6_DwcMatch_GetCtrl()->match_type == DWC_MATCH_TYPE_ANYBODY) {
        Upper6_DwcMatch_SetState(DWC_MATCH_STATE_WAIT_HOST);
        if (DwcMatch_HandleSbError(Upper6_DwcMatch_StartSbSearch(0)))
            return 0;
    } else if (Upper6_DwcMatch_GetCtrl()->match_type == DWC_MATCH_TYPE_FRIENDS_SEARCH) {
        if (Upper6_DwcMatch_DispatchSuspend(Upper6_DwcMatch_SendHostSync(0, 0, cancel_reason)))
            return 0;
    } else if (Upper6_DwcMatch_GetCtrl()->match_type == DWC_MATCH_TYPE_FRIENDS_CLIENT) {
        DwcMatch_HandleError(DWC_ERROR_NETWORK, DWC_ECODE_MATCH_CANCEL_ERR);
        return 0;
    }
    return 1;
}
