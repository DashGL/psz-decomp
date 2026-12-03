// FUN_020552d4 - readable. matched: src/arm9/FUN_020552d4.c
/* Store a received peer packet into the active WM data-sharing ring slot and update bitmaps under IRQ lock. */
#include "psz_arm_tail_v1.h"

void WMi_DataSharingReceiveData(At1WmDataSharingInfo *ds_info, int aid, void *recv_data)
{
    u16 aid_bit = AT1_U16(1 << aid);
    u16 slot_idx;
    int dst_addr;

    if ((ds_info->aid_bitmap & aid_bit) == 0)
        return;
    slot_idx = ds_info->write_index;
    if ((ds_info->slots[slot_idx].received_bitmap & aid_bit) == 0) {
        if (ds_info->double_mode != 1)
            return;
        slot_idx = (slot_idx + 1) & WM_DS_RING_MASK;
        if ((ds_info->slots[slot_idx].received_bitmap & aid_bit) == 0)
            return;
    }
    dst_addr = WMi_GetDataSetPtr(ds_info, ds_info->aid_bitmap, ds_info->slots[slot_idx].payload, aid);
    if (recv_data)
        AT1_MI_CpuCopy16(recv_data, dst_addr, ds_info->data_length);
    else
        AT1_MI_CpuFill16(0, dst_addr, ds_info->data_length);
    {
        int irq_state = AT1_OS_DisableInterrupts();
        ds_info->slots[slot_idx].received_bitmap &= ~aid_bit;
        ds_info->slots[slot_idx].sent_bitmap |= aid_bit;
        AT1_OS_RestoreInterrupts(irq_state);
    }
}
