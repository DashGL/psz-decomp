// FUN_020e7c68 - readable. matched: src/arm9/FUN_020e7c68.c
/* Notify retained peers of excluded PIDs and close all excluded peer connections. */
#include "psz_upper_v6.h"

s32 DwcMatch_DropExcludedPeers(s32 keep_aid_mask)
{
    s32 drop_pids[DWC_CONN_MAX_SLOTS];
    s32 keep_pids[DWC_CONN_MAX_SLOTS];
    s32 drop_count = 0;
    s32 keep_count = 0;
    s32 slot_idx;
    for (slot_idx = 1; slot_idx <= Upper6_DwcMatch_GetCtrl()->num_clients; slot_idx++) {
        if (keep_aid_mask & (1 << Upper6_DwcMatch_GetCtrl()->peer_aids[slot_idx])) {
            keep_pids[keep_count] = Upper6_DwcMatch_GetCtrl()->peer_pids[slot_idx];
            keep_count++;
        } else {
            drop_pids[drop_count] = Upper6_DwcMatch_GetCtrl()->peer_pids[slot_idx];
            drop_count++;
        }
    }
    for (slot_idx = 0; slot_idx < keep_count; slot_idx++) {
        if (Upper6_DwcMatch_DispatchSuspend(
                Upper6_DwcMatch_SendCommand(DWC_MATCH_CMD_DROP_PEERS, keep_pids[slot_idx], 0, 0, drop_pids, drop_count)))
            return 0;
    }
    Upper6_DwcMatch_GetCtrl()->close_state = DWC_MATCH_CLOSE_SINGLE;
    for (slot_idx = 0; slot_idx < drop_count; slot_idx++) {
        s32 peer_aid = DwcMatch_FindAidByProfileId(drop_pids[slot_idx], 0);
        if (peer_aid != DWC_MATCH_AID_INVALID)
            DwcMain_CloseConnectionByAid(peer_aid);
    }
    Upper6_DwcMatch_GetCtrl()->close_state = DWC_MATCH_CLOSE_IDLE;
    return 1;
}
