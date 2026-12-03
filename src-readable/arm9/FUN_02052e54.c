// FUN_02052e54 - readable. matched: src/arm9/FUN_02052e54.c
/* Pack a variadic Wireless Manager command into a shared buffer and send it over PXI. */
#include "psz_nitro_arm_v5.h"

s32 WMi_SendCommand(u16 api_id, u16 param_num, ...)
{
    s32 send_res;
    N5VaList args_ptr;
    s32 idx;
    WMCommandPacket *pkt = WMi_GetSystemCommandBuf();
    if (!pkt)
        return WM_ERRCODE_FIFO_ERROR;
    pkt->api_id = api_id;
    args_ptr = N5_VA_START(param_num);
    for (idx = 0; idx < param_num; idx++)
        pkt->args[idx] = N5_VA_ARG(args_ptr, u32);
    DC_StoreRange(pkt, WM_CMD_BUF_BYTES);
    send_res = PXI_SendWordByFifo(WM_PXI_TAG, N5_U32(pkt), 0);
    OS_SendMessage(N5_PTR(g_WmCmdQueue), N5_S32(pkt), WM_MSG_BLOCK);
    return send_res < 0 ? WM_ERRCODE_FIFO_ERROR : WM_ERRCODE_OPERATING;
}
