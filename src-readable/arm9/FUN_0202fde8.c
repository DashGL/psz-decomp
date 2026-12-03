// FUN_0202fde8 - readable. matched: src/arm9/FUN_0202fde8.c
/* Transmit a zero-length DCF keep-alive frame to the connected AP while in DCF phase. */
#include "psz_nns_arm_v3.h"

void WCMi_SendKeepAliveNullPacket(void)
{
    WcmWork3 *work = WCMi_GetSystemWork();

    if (!work)
        return;
    if (work->phase != WCM_PHASE_DCF_ACTIVE)
        return;
    if (work->reset_requested == 1)
        return;
    if (!WCMi_TryLockDcfMutex(g_WcmDcfMutexV3))
        return;
    if (WM_SetDCFData(NNS3_FN_PTR(WCMi_DcfKeepAliveCallback), work->bss_mac, work->dcf_send_buf, 0) == WCM_WM_ERR_OPERATING_V3)
        return;
    WCMi_UnlockDcfMutex(g_WcmDcfMutexV3);
}
