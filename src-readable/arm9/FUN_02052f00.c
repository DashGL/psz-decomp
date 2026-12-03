// FUN_02052f00 - readable. matched: src/arm9/FUN_02052f00.c
/* Copy a prebuilt Wireless Manager command structure into a shared buffer and send over PXI. */
#include "psz_nitro_arm_v5.h"

s32 WMi_SendCommandDirect(void *cmd_data, u32 cmd_size)
{
    void *cmd_buf = WMi_GetSystemCommandBuf();
    s32 send_res;
    if (!cmd_buf)
        return WM_ERRCODE_FIFO_ERROR;
    MI_CpuCopy8(cmd_data, cmd_buf, cmd_size);
    DC_StoreRange(cmd_buf, cmd_size);
    send_res = PXI_SendWordByFifo(WM_PXI_TAG, N5_U32(cmd_buf), 0);
    OS_SendMessage(N5_PTR(g_WmCmdQueue), N5_S32(cmd_buf), WM_MSG_BLOCK);
    return send_res < 0 ? WM_ERRCODE_FIFO_ERROR : WM_ERRCODE_OPERATING;
}
