// FUN_020553a0 - readable. matched: src/arm9/FUN_020553a0.c
/* Advance the WM data-sharing write ring slot and transmit the completed data set to connected peers. */
#include "psz_arm_tail_v1.h"

void WMi_DataSharingAdvance(At1WmDsRing *ring, int is_local_clear)
{
    u32 irq_state = AT1_OS_DisableInterrupts();

    if (!ring->slots[ring->write_idx][0]) {
        u16 peers = WMi_GetConnectedAidBitmap();
        u16 prev_slot = ring->write_idx;
        u16 next_slot = AT1_U16((prev_slot + 1) & WM_DS_RING_MASK);
        u16 clear_slot = (ring->double_mode == 1) ? AT1_U16((next_slot + 1) & WM_DS_RING_MASK) : next_slot;
        int send_err;

        AT1_WM_CALL_MI_FILL16(0, ring->slots[clear_slot], 0x200);
        ring->slots[clear_slot][0] = AT1_U16(ring->aid_bitmap & (peers | 1));
        ring->write_idx = next_slot;
        ring->slots[prev_slot][0] = ring->aid_bitmap;
        if (is_local_clear == 1)
            ring->slots[prev_slot][0] &= ~1u;
        AT1_OS_RestoreInterrupts(irq_state);

        send_err = WMi_SetMPDataToPortEx(AT1_FN_PTR(WMi_DataSharingPortCallback), ring, ring->slots[prev_slot],
                                         ring->data_set_length, AT1_U16(ring->aid_bitmap & peers), ring->port_num, 1);
        if (send_err == WM_ERRCODE_SEND_QUEUE_FULL) {
            ring->seq_nums[prev_slot] = 0xffff;
            ring->send_idx = AT1_U16((ring->send_idx + 1) & WM_DS_RING_MASK);
            return;
        }
        if (send_err != WM_ERRCODE_SUCCESS && send_err != WM_ERRCODE_OPERATING)
            ring->state = WM_DS_STATE_ERROR;
    } else
        AT1_OS_RestoreInterrupts(irq_state);
}
