// FUN_020e6fc4 - readable. matched: src/arm9/FUN_020e6fc4.c
/* Send a suspend match command to the target peer and clear suspend_pid. */
#include "psz_upper_v6.h"

s32 DwcMatch_SendSuspendCommand(s32 target_pid)
{
    s32 send_status = Upper6_DwcMatch_SendCommand(
        DWC_MATCH_CMD_SUSPEND,
        target_pid,
        Upper6_DwcMatch_GetCtrl()->peer_ips[0],
        Upper6_DwcMatch_GetCtrl()->peer_ports[0],
        0,
        0);
    Upper6_DwcMatch_GetCtrl()->suspend_pid = 0;
    return send_status;
}
