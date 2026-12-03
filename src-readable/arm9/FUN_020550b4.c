// FUN_020550b4 - readable. matched: src/arm9/FUN_020550b4.c
/* Dispatch Wireless Manager port callback events to the active DataSharing ring buffer. */
#include "psz_nitro_arm_v5.h"

void WMi_DataSharingReceiveCallback(WMPortRecvCallback *event)
{
    WMDataSharingInfo *ds_info = event->ds_info;
    if (!ds_info)
        return;
    if (event->errcode == WM_ERRCODE_SUCCESS) {
        switch (event->state) {
        case WM_PORT_STATE_PORT_RECV:
            WMi_DataSharingReceiveData(ds_info, event->aid, event->data);
            WMi_DataSharingAdvance(ds_info, 0);
            break;
        case WM_PORT_STATE_PORT_SEND:
            WMi_DataSharingAdvance(ds_info, 0);
            break;
        case WM_PORT_STATE_CONNECTED:
            break;
        case WM_PORT_STATE_DISCONNECTED:
        case WM_PORT_STATE_DISCONNECTED_SELF: {
            u16 peer_aid = event->aid;
            u32 aid_mask = 1u << peer_aid;
            OSIntrMode prev_irq = OS_DisableInterrupts();
            u32 slot_idx = ds_info->write_index;
            ds_info->ds[slot_idx].aid_bitmap &= ~aid_mask;
            if (ds_info->double_mode == 1) {
                slot_idx = N5_U16((slot_idx + 1) & 3);
                ds_info->ds[slot_idx].aid_bitmap &= ~aid_mask;
            }
            OS_RestoreInterrupts(prev_irq);
            WMi_DataSharingAdvance(ds_info, 0);
            if (ds_info->double_mode == 1)
                WMi_DataSharingAdvance(ds_info, 0);
            break;
        }
        }
    } else
        ds_info->state = WM_DS_STATE_ERROR;
}
