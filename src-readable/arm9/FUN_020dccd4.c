// FUN_020dccd4 - readable. matched: src/arm9/FUN_020dccd4.c
/* Configure the DWC backup-manager Wi-Fi scan parameters and start an asynchronous WM_StartScanEx sweep. */
#include "psz_upper_v9.h"

s32 DwcBm_StartScan(void *user_callback)
{
    s32 status;
    if (!user_callback)
        return -1;
    g_DwcBmWork->scan_param.scan_buf = g_DwcBmWork->scan_buf;
    g_DwcBmWork->scan_param.scan_buf_size = DWC_BM_SCAN_BUF_SIZE;
    g_DwcBmWork->scan_param.channel_list = Upper9_WmGetAllowedChannels();
    g_DwcBmWork->scan_param.max_channel_time = Upper9_WmGetDispersionScanTime();
    g_DwcBmWork->scan_param.scan_type = 1;
    MI_CpuFill8(g_DwcBmWork->scan_param.bssid, 0xff, DWC_BM_BSSID_LEN);
    g_DwcBmWork->user_cb = user_callback;
    g_DwcBmWork->scan_active = 1;
    status = Upper9_WmStartScanEx(DwcBm_ScanCallback, &g_DwcBmWork->scan_param);
    if (status == DWC_BM_WM_ERR_OPERATING)
        status = 0;
    return status;
}
