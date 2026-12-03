// FUN_020e4c30 - readable. matched: src/arm9/FUN_020e4c30.c
/* Handle a matchmaking cancellation or disconnect event, cancelling NATNeg and closing sockets as needed. */
#include "psz_upper_v9.h"

s32 DwcMatch_OnCancelDone(s32 err_type, s32 err_offset)
{
    if (Dwc_GetMainState() != DWC_MAIN_STATE_MATCHING)
        return 0;
    if (DwcMatch_GetControl()->match_type == DWC_MATCH_TYPE_FRIEND_SCC)
        return 1;
    if (err_type) {
        DwcMatch_SetError(err_type, err_offset - DWC_MATCH_ERR_CODE_BASE);
        return 1;
    }
    DwcMatch_GetControl()->node_aids[0] = 0;
    if (DwcMatch_GetControl()->qr2_shutdown_flag == 1 ||
        DwcMatch_GetControl()->close_state == 1 ||
        DwcMatch_GetControl()->close_state == 2)
        return 1;
    if (DwcMatch_GetControl()->nn_cookie) {
        NatNeg_Cancel(DwcMatch_GetControl()->nn_cookie);
        DwcMatch_GetControl()->nn_cookie = 0;
    }
    if (DwcMatch_GetControl()->cancel_state) {
        if (!DwcMatch_GetControl()->close_state) {
            DwcMatch_GetControl()->close_state = 3;
            Gti2_CloseAllConnectionsHard(*DwcMatch_GetControl()->gt2_socket_ptr);
        }
    } else if (DwcMatch_GetControl()->match_type == DWC_MATCH_TYPE_SC_SV)
        DwcMatch_SetError(6, DWC_MATCH_ERR_CLIENT_CANCEL);
    else if (DwcMatch_GetControl()->wait_close_flag)
        DwcMatch_AbortWaitClose();
    else if (DwcMatch_GetControl()->match_state == 1) {
        DwcMatch_SetState(DWC_MATCH_STATE_CLOSING);
        DwcMatch_GetControl()->state_tick = Upper9_OsGetTick();
    } else
        DwcMatch_FinishCancel(1);
    return 1;
}
