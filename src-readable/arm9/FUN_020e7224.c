// FUN_020e7224 - readable. matched: src/arm9/FUN_020e7224.c
/* Broadcast the updated client list to all connected peers and close the GT2 socket. */
#include "psz_upper_v6.h"

s32 DwcMatch_BroadcastNewClientList(void)
{
    s32 slot_idx;
    s32 cmd_err;
    for (slot_idx = 1; slot_idx <= Upper6_DwcMatch_GetCtrl()->num_clients; slot_idx++) {
        cmd_err = Upper6_DwcMatch_SendCommand(
            DWC_MATCH_CMD_NEW_CLIENT_LIST,
            Upper6_DwcMatch_GetCtrl()->peer_pids[slot_idx],
            Upper6_DwcMatch_GetCtrl()->peer_ips[slot_idx],
            Upper6_DwcMatch_GetCtrl()->peer_ports[slot_idx],
            &Upper6_DwcMatch_GetCtrl()->pending_peer_count,
            Upper6_DwcMatch_GetCtrl()->pending_peer_count + 1);
        if (cmd_err)
            return cmd_err;
    }
    Upper6_DwcMatch_GetCtrl()->cancel_ack_flag = 0;
    Upper6_DwcMatch_GetCtrl()->pending_cancel_pid = 0;
    Upper6_DwcMatch_GetCtrl()->close_state = DWC_MATCH_CLOSE_ALL;
    Upper6_Gt2_CloseAllConnections(*Upper6_DwcMatch_GetCtrl()->gt2_socket_ptr);
    Upper6_DwcMatch_GetCtrl()->close_state = DWC_MATCH_CLOSE_IDLE;
    return 0;
}
