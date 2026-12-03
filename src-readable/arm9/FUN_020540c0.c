// FUN_020540c0 - readable. matched: src/arm9/FUN_020540c0.c
/* Validate extended wireless scan parameters and send a WM_StartScanEx (0x26) command packet to ARM7. */
#include "psz_arm_tail_v1.h"

int WM_StartScanEx(int callback, At1WmScanExParam *scan_cfg)
{
    At1WmScanExCmdPacket cmd_pkt;
    int err;
    u16 scan_type;

    err = WMi_CheckStateEx(3, 2, 3, 5);
    if (err)
        return err;
    if (!scan_cfg)
        return WM_ERRCODE_INVALID_PARAM;
    if (!scan_cfg->scan_buf)
        return WM_ERRCODE_INVALID_PARAM;
    if (scan_cfg->scan_buf_size > WM_MAX_SCAN_EX_BUF_SIZE)
        return WM_ERRCODE_INVALID_PARAM;
    if (scan_cfg->ssid_len > WM_MAX_SSID_LEN)
        return WM_ERRCODE_INVALID_PARAM;
    scan_type = scan_cfg->scan_type;
    if (scan_type && scan_type != 1 && scan_type != 2 && scan_type != 3)
        return WM_ERRCODE_INVALID_PARAM;
    if (scan_type == 2 || scan_type == 3)
        if (scan_cfg->ssid_match_len > WM_MAX_SSID_LEN)
            return WM_ERRCODE_INVALID_PARAM;
    WMi_SetCallbackTable(WM_APIID_START_SCAN_EX, callback);
    cmd_pkt.command = WM_APIID_START_SCAN_EX;
    cmd_pkt.channel_list = scan_cfg->channel_list;
    cmd_pkt.scan_buf = scan_cfg->scan_buf;
    cmd_pkt.scan_buf_size = scan_cfg->scan_buf_size;
    cmd_pkt.max_channel_time = scan_cfg->max_channel_time;
    AT1_MI_CpuCopy8(scan_cfg->bssid, cmd_pkt.bssid, 6);
    cmd_pkt.scan_type = scan_cfg->scan_type;
    cmd_pkt.ssid_match_len = scan_cfg->ssid_match_len;
    cmd_pkt.ssid_len = scan_cfg->ssid_len;
    AT1_MI_CpuCopy8(scan_cfg->ssid, cmd_pkt.ssid, WM_MAX_SSID_LEN);
    if (!WMi_SendCommandDirect(&cmd_pkt, sizeof(cmd_pkt)))
        return WM_ERRCODE_OPERATING;
}
