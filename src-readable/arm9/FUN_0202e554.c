// FUN_0202e554 - readable. matched: src/arm9/FUN_0202e554.c
/* Populate the WCM scan parameter block from options, channel list, BSSID, and SSID filter. */
#include "psz_nns_arm_v4.h"

void WCMi_InitScanParam(const void *bssid, const u8 *ssid, u32 option)
{
    WcmWork4 *work;
    s32 chan_idx, ssid_len;
    u16 scan_time;

    WCM_UpdateOption(option);
    work = g_WcmWork4;
    work->scan_param_buf = work->scan_buf;
    g_WcmWork4->scan_param_buf_size = WCM_SCAN_BUF_SIZE;
    chan_idx = WCMi_SelectNextChannel4(0);
    g_WcmWork4->scan_param_channel_list = NNS4_U16((1 << chan_idx) >> 1);
    scan_time = g_WcmWork4->max_scan_time;
    if (!scan_time)
        scan_time = WM_GetDispersionScanPeriod4();
    work = g_WcmWork4;
    work->scan_param_max_time = scan_time;
    work = g_WcmWork4;
    work->scan_param_scan_type = NNS4_WCM_ACTIVE_SCAN_MODE(work->option);
    if (!bssid)
        MI_CpuCopy8(k_WcmAnyBssid, g_WcmWork4->scan_param_bssid, WCM_MAC_ADDR_LEN);
    else
        MI_CpuCopy8(bssid, g_WcmWork4->scan_param_bssid, WCM_MAC_ADDR_LEN);
    if (!ssid || ssid == k_WcmAnySsid) {
        MI_CpuCopy8(k_WcmAnySsid, g_WcmWork4->scan_param_ssid, WCM_SSID_MAX_LEN);
        g_WcmWork4->scan_param_ssid_len = 0;
    } else {
        MI_CpuCopy8(ssid, g_WcmWork4->scan_param_ssid, WCM_SSID_MAX_LEN);
        for (ssid_len = 0; ssid_len < WCM_SSID_MAX_LEN; ssid_len++, ssid++) {
            if (!*ssid)
                break;
        }
        g_WcmWork4->scan_param_ssid_len = NNS4_U16(ssid_len);
    }
    g_WcmWork4->scan_count = 0;
}
