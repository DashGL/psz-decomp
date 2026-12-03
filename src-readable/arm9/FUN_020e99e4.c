// FUN_020e99e4 - readable. matched: src/arm9/FUN_020e99e4.c
/* Initialize the DWC transport control block, split size limit, and send stats. */
#include "psz_upper_v4.h"

void DwcTransport_Init(DwcTransportCtrl *ctrl)
{
    g_DwcTransportCtrl = ctrl;
    MI_CpuFill8(ctrl, 0, DWC_TRANSPORT_CTRL_BYTES);
    g_DwcTransportCtrl->send_split_max = DWC_TRANSPORT_SPLIT_MAX;
    DwcTransport_ResetSendStats();
}
