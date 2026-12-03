// FUN_020e7fd0 - readable. matched: src/arm9/FUN_020e7fd0.c
/* Send a matchmaking control command and update the control-command timestamp. */
#include "psz_upper_v6.h"

s32 DwcMatch_SendControlCommand(s32 target_pid, s32 cmd_id)
{
    s32 extra_pid;
    s32 word_count;
    DwcMatchCtrl *ctrl;
    if (cmd_id == DWC_MATCH_CMD_RESEND_TARGET) {
        extra_pid = Upper6_DwcMatch_GetCtrl()->new_client_pid;
        word_count = 1;
    } else
        word_count = 0;
    if (Upper6_DwcMatch_DispatchSuspend(
            Upper6_DwcMatch_SendCommand(cmd_id, target_pid, 0, 0, &extra_pid, word_count)))
        return 0;
    ctrl = Upper6_DwcMatch_GetCtrl();
    ctrl->ctrl_cmd_tick = Upper6_OsGetTick();
    return 1;
}
