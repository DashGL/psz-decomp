// FUN_02053fd4 - readable. matched: src/arm9/FUN_02053fd4.c
/* Validate parameters and dispatch a WM_StartScan (command 10) request to the wireless ARM7 subsystem. */
#include "psz_arm_tail_v1.h"

int WM_StartScan(u32 callback, At1WmScanParam *scan_cfg)
{
    At1WmScanCmdPacket pkt;
    int err = WMi_CheckStateEx(3, 2, 3, 5);

    if (err)
        return err;
    if (!scan_cfg)
        return WM_ERRCODE_INVALID_PARAM;
    if (!scan_cfg->scan_buf)
        return WM_ERRCODE_INVALID_PARAM;
    if (scan_cfg->channel < 1 || scan_cfg->channel > 14)
        return WM_ERRCODE_INVALID_PARAM;
    WMi_SetCallbackTable(WM_APIID_START_SCAN, callback);
    pkt.command = WM_APIID_START_SCAN;
    pkt.channel = scan_cfg->channel;
    pkt.scan_buf = scan_cfg->scan_buf;
    pkt.max_channel_time = scan_cfg->max_channel_time;
    pkt.bssid[0] = scan_cfg->bssid[0];
    pkt.bssid[1] = scan_cfg->bssid[1];
    pkt.bssid[2] = scan_cfg->bssid[2];
    pkt.bssid[3] = scan_cfg->bssid[3];
    pkt.bssid[4] = scan_cfg->bssid[4];
    pkt.bssid[5] = scan_cfg->bssid[5];
    err = WMi_SendCommandDirect(&pkt, sizeof(pkt));
    return err ? err : WM_ERRCODE_OPERATING;
}
