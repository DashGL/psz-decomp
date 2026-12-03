// FUN_020e354c - readable. matched: src/arm9/FUN_020e354c.c
/* Stop accepting new clients on a friend-match host, or defer until host is waiting. */
#include "psz_upper_v6.h"

s32 DwcMatch_StopServerAccept(void (*done_cb)(s32), s32 done_param)
{
    if (Upper6_DwcError_HasError() || Upper6_DwcMatch_GetCtrl() == 0
        || Upper6_DwcMatch_GetCtrl()->match_type != DWC_MATCH_TYPE_FRIENDS_HOST
        || (Upper6_DwcMain_GetState() != DWC_STATE_MATCHING && Upper6_DwcMain_GetState() != DWC_STATE_CONNECTED))
        return 0;
    if (Upper6_DwcMatch_GetCtrl()->match_state == DWC_MATCH_STATE_HOST_WAITING) {
        DwcMatchCtrl *ctrl = Upper6_DwcMatch_GetCtrl();
        ctrl->target_clients = Upper6_DwcMatch_GetCtrl()->num_clients;
        DwcMatch_UpdateHostStatus();
        if (done_cb)
            done_cb(done_param);
    } else {
        Upper6_DwcMatch_GetCtrl()->stop_accept_cb = done_cb;
        Upper6_DwcMatch_GetCtrl()->stop_accept_param = done_param;
        Upper6_DwcMatch_GetCtrl()->stop_accept_pending = 1;
    }
    return 1;
}
