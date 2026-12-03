// FUN_020dc718 - readable. matched: src/arm9/FUN_020dc718.c
/* Return non-zero if a buffer begins with the 8-byte Nintendo Wi-Fi USB Connector prefix 'NWCUSBAP'. */
#include "psz_upper_v3.h"

s32 DwcBm_IsUsbApSsid(const void *ssid_buf)
{
    return Upper_MemCmp(ssid_buf, g_DwcBmUsbApSsid, DWC_BM_SSID_PREFIX_LEN) == 0;
}
