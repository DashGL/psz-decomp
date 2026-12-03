// FUN_0202fe9c - readable. matched: src/arm9/FUN_0202fe9c.c
/* Return the connected AP's SSID buffer and optional byte length when active in DCF phase. */
#include <psz_nns_arm_v2.h>

void *WCMi_GetConnectedSsid(u16 *out_len)
{
    void *ssid_ptr = 0;
    u16 ssid_len = 0;
    WcmWork *work = WCMi_GetSystemWork();
    OSIntrMode saved_irq = OS_DisableInterrupts();

    if (work && work->phase == WCM_PHASE_DCF && !work->reset_requested) {
        ssid_len = work->ssid_len;
        ssid_ptr = work->ssid;
    }
    OS_RestoreInterrupts(saved_irq);
    if (out_len)
        *out_len = ssid_len;
    return ssid_ptr;
}
