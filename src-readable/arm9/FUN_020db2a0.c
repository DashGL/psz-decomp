// FUN_020db2a0 - readable. matched: src/arm9/FUN_020db2a0.c
/* Handle WCM async notification events for disconnect reason codes and scan results. */
#include "psz_upper_v8.h"

void DwcAc_WcmNotifyCallback(DwcAcWcmNotify *notify)
{
    DwcAcScanWork *scan = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_SCAN);
    if (notify->event_type == DWC_AC_WCM_EVENT_DISCONNECT) {
        if (notify->status) {
            switch (notify->reason) {
            case 0xd:
                scan->disconnect_reason = 1;
                return;
            case 0xf:
                scan->disconnect_reason = 2;
                return;
            case 0x11:
                scan->disconnect_reason = 3;
                return;
            default:
                scan->disconnect_reason = 4;
                return;
            }
        }
    } else if (notify->event_type == DWC_AC_WCM_EVENT_SCAN)
        DwcAc_HandleScanResult(notify->scan_data);
}
