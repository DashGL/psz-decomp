// FUN_020e1908 - readable. matched: src/arm9/FUN_020e1908.c
/* Update DWC main state and AID tables when matchmaking completes or cancels, then invoke the user callback. */
#include "psz_upper_v9.h"

void Dwc_OnMatchedCallback(s32 error, s32 cancel, s32 is_self, s32 is_server, s32 peer_idx)
{
    if (!error && cancel) {
        if (!g_DwcMainCtrl->match_cancel_flag) {
            DwcMatch_CancelMatch();
            Dwc_SetMainState(DWC_MAIN_STATE_ONLINE);
        }
    } else if (!error) {
        s32 idx;
        Dwc_SetMainState(DWC_MAIN_STATE_CONNECTED);
        for (idx = 0; idx <= g_DwcMainCtrl->num_hosts; idx++) {
            if (g_DwcMainCtrl->profile_id == g_DwcMainCtrl->host_pids[idx]) {
                g_DwcMainCtrl->my_aid = g_DwcMainCtrl->aid_list[idx];
                break;
            }
        }
    }
    g_DwcMainCtrl->aid_bitmap = Dwc_BuildAidBitmap(g_DwcMainCtrl->aid_list, g_DwcMainCtrl->num_hosts + 1);
    DwcMatch_SyncAidList();
    if (g_DwcMainCtrl->match_type == DWC_MATCH_TYPE_FRIEND_SCC || g_DwcMainCtrl->match_type == DWC_MATCH_TYPE_SC_SV)
        g_DwcMainCtrl->matched_scc_cb(error, cancel, is_self, is_server, peer_idx, g_DwcMainCtrl->matched_scc_cb_arg);
    else
        g_DwcMainCtrl->matched_cb(error, cancel, g_DwcMainCtrl->matched_cb_arg);
    if (error && g_DwcMainCtrl && g_DwcMainCtrl->state == DWC_MAIN_STATE_MATCHING)
        Dwc_SetMainState(DWC_MAIN_STATE_ONLINE);
}
