// FUN_020e79fc - readable. matched: src/arm9/FUN_020e79fc.c
/* Send a cancel-acknowledgement command to a pending peer if cancel_ack_flag is set. */
#include "psz_upper_v6.h"

s32 DwcMatch_SendCancelAck(void)
{
    s32 send_status = 0;
    s32 zero_payload = 0;
    if (Upper6_DwcMatch_GetCtrl()->cancel_ack_flag
        && Upper6_DwcMatch_GetCtrl()->pending_cancel_pid
        && Upper6_DwcMatch_GetCtrl()->pending_cancel_pid != Upper6_DwcMatch_GetCtrl()->own_pid) {
        DwcMatchCtrl *ctrl_pid = Upper6_DwcMatch_GetCtrl();
        DwcMatchCtrl *ctrl_ip = Upper6_DwcMatch_GetCtrl();
        DwcMatchCtrl *ctrl_idx_ip = Upper6_DwcMatch_GetCtrl();
        DwcMatchCtrl *ctrl_port = Upper6_DwcMatch_GetCtrl();
        DwcMatchCtrl *ctrl_idx_port = Upper6_DwcMatch_GetCtrl();
        send_status = Upper6_DwcMatch_SendCommand(
            DWC_MATCH_CMD_CANCEL_ACK,
            ctrl_pid->pending_cancel_pid,
            ctrl_ip->peer_ips[ctrl_idx_ip->num_clients + 1],
            ctrl_port->peer_ports[ctrl_idx_port->num_clients + 1],
            &zero_payload,
            1);
        Upper6_DwcMatch_GetCtrl()->cancel_ack_flag = 0;
        Upper6_DwcMatch_GetCtrl()->pending_cancel_pid = 0;
    }
    return send_status;
}
