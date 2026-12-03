// FUN_02054404 - readable. matched: src/arm9/FUN_02054404.c
/* Validate MP buffers and wireless status, then issue a WM_StartMP (0x0e) command packet to ARM7. */
#include "psz_arm_tail_v1.h"

int WMi_StartMP(int cb, int recv_buf, int recv_size, int send_buf, u16 send_size, const void *def_param)
{
    At1WmStartMpCmd cmd_pkt;
    At1WmArm7Status *arm7_status = AT1_WM_ARM7_STATUS(WMi_GetSystemWork());
    int err = WMi_CheckStateEx(2, 7, 8);

    if (err)
        return err;
    DC_InvalidateRange(&arm7_status->dcf_flag, 2);
    DC_InvalidateRange(&arm7_status->vblank_sync_flag, 2);
    if (arm7_status->dcf_flag && arm7_status->vblank_sync_flag != 1)
        return WM_ERRCODE_ILLEGAL_STATE;
    DC_InvalidateRange(&arm7_status->mp_flag, 4);
    if (arm7_status->mp_flag == 1)
        return WM_ERRCODE_ILLEGAL_STATE;
    if (recv_size & 0x3f)
        return WM_ERRCODE_INVALID_PARAM;
    if (send_size & 0x1f)
        return WM_ERRCODE_INVALID_PARAM;
    DC_InvalidateRange(&arm7_status->mp_ignore_size_check, 2);
    if (!arm7_status->mp_ignore_size_check) {
        if (recv_size < WMi_GetMinMpRecvSize())
            return WM_ERRCODE_INVALID_PARAM;
        if (send_size < WMi_GetMinMpSendSize())
            return WM_ERRCODE_INVALID_PARAM;
    }
    WMi_SetCallbackTable(WM_APIID_START_MP, cb);
    AT1_MI_CpuFill32(0, &cmd_pkt, sizeof(cmd_pkt));
    cmd_pkt.command = WM_APIID_START_MP;
    cmd_pkt.recv_buf = recv_buf;
    cmd_pkt.recv_buf_size_half = AT1_U32(recv_size) >> 1;
    cmd_pkt.send_buf = send_buf;
    cmd_pkt.send_buf_size = send_size;
    AT1_MI_CpuFill32(0, cmd_pkt.reserved, sizeof(cmd_pkt.reserved));
    AT1_MI_CpuCopy32(def_param, cmd_pkt.default_param, sizeof(cmd_pkt.default_param));
    err = WMi_SendCommandDirect(&cmd_pkt, sizeof(cmd_pkt));
    if (!err)
        return WM_ERRCODE_OPERATING;
    return err;
}
