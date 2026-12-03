// FUN_020e7194 - readable. matched: src/arm9/FUN_020e7194.c
/* Handle NAT negotiation failure by aborting client mode or retrying search/connect. */
#include "psz_upper_v6.h"

s32 DwcMatch_OnNatNegFailed(s32 unused_peer)
{
    s32 status = 1;
    if (Upper6_DwcMatch_GetCtrl()->match_type == DWC_MATCH_TYPE_FRIENDS_CLIENT) {
        if (Upper6_DwcMatch_GetCtrl()->num_clients)
            Upper6_DwcMatch_CloseAllConns();
        DwcMatch_HandleError(DWC_ERROR_NETWORK, DWC_ECODE_MATCH_NN_FAIL_ERR);
        return 0;
    }
    Upper6_DwcMatch_GetCtrl()->max_clients = Upper6_DwcMatch_GetCtrl()->num_clients;
    Upper6_DwcMatch_GetCtrl()->target_host_pid = 0;
    if (Upper6_DwcMatch_GetCtrl()->natneg_cookie) {
        Upper6_NatNeg_Cancel(Upper6_DwcMatch_GetCtrl()->natneg_cookie);
        Upper6_DwcMatch_GetCtrl()->natneg_cookie = 0;
    }
    if (Upper6_DwcMatch_GetCtrl()->num_clients)
        Upper6_DwcMatch_AbortIfNotClose();
    else {
        Upper6_DwcMatch_SetState(DWC_MATCH_STATE_CONNECTING);
        status = DwcMatch_ResumeAfterCancel(0);
    }
    return status;
}
