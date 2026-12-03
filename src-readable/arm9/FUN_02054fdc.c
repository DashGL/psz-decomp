// FUN_02054fdc - readable. matched: src/arm9/FUN_02054fdc.c
/* Handle WM port send-completion callbacks for data-sharing sessions, advancing or rolling back ring state. */
#include "psz_arm_tail_v1.h"

void WMi_DataSharingPortCallback(At1WmPortCallbackMsg *msg)
{
    At1WmArm9PortEntry *port_entry = WMi_GetPortEntry(WMi_GetSystemWork(), msg->port);
    void *port_cb = port_entry->callback;
    At1WmDataSharingInfo *ds_info = port_entry->ds_info;
    int is_parent;
    u16 err_code;

    if (port_cb != AT1_FN_PTR(WMi_DataSharingParentCb) && port_cb != AT1_FN_PTR(WMi_DataSharingChildCb))
        return;
    if (!ds_info)
        return;
    if (ds_info != msg->arg)
        return;
    is_parent = WMi_IsParentMode();
    err_code = msg->err_code;
    if (err_code == WM_ERRCODE_SUCCESS) {
        if (is_parent)
            return;
        ds_info->seq_nums[ds_info->send_index] = msg->length >> 1;
        ds_info->send_index = (ds_info->send_index + 1) & WM_DS_RING_MASK;
        return;
    }
    if (err_code == WM_ERRCODE_PORT_SEND_FAILURE) {
        if (is_parent)
            ds_info->send_index = (ds_info->send_index + 3) & WM_DS_RING_MASK;
        ds_info->state = WM_DS_STATE_SEND_FAILED;
        return;
    }
    ds_info->state = WM_DS_STATE_ERROR;
}
