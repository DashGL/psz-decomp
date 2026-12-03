// FUN_02052dfc - readable. matched: src/arm9/FUN_02052dfc.c
/* Pop the next available Wireless Manager ARM7 command buffer from the internal queue. */
#include "psz_nitro_arm_v4.h"

void *WMi_GetSystemCommandBuf(void)
{
    void *cmd_buf;
    if (!OS_ReceiveMessage(g_WmCmdQueue, &cmd_buf, WM_MSG_NOBLOCK))
        return 0;
    DC_InvalidateRange(cmd_buf, WM_CMD_HEADER_BYTES);
    if (WM_CMD_HEADER(cmd_buf) & WM_CMD_BUF_FREE_BIT)
        return cmd_buf;
    OS_JamMessage(g_WmCmdQueue, cmd_buf, WM_MSG_BLOCK);
    return 0;
}
