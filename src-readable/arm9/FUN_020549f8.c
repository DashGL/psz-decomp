// FUN_020549f8 - readable. matched: src/arm9/FUN_020549f8.c
/* Initialize a WM data-sharing session ring, register port callbacks, and prime initial parent MP frames. */
#include "psz_arm_tail_v1.h"

int WM_StartDataSharing(At1WmDsRing *ring, u32 channel, u32 aid_mask, u32 data_len, int double_mode)
{
    u32 my_aid, member_count;
    u8 *slot_buf;
    u32 peers = 1;
    int slot_i, init_j, err;

    err = WMi_CheckStateEx(2, 9, 10);
    if (err)
        return err;
    if (!ring)
        return WM_ERRCODE_INVALID_PARAM;
    if (channel >= 16)
        return WM_ERRCODE_INVALID_PARAM;
    if (!aid_mask)
        return WM_ERRCODE_INVALID_PARAM;
    my_aid = WMi_IsParentMode();
    if (!my_aid)
        peers = WMi_GetConnectedAidBitmap();
    AT1_MI_CpuFillFast(0, ring, sizeof(At1WmDsRing));
    ring->write_idx = 0;
    ring->send_idx = 0;
    ring->read_idx = 0;
    ring->data_length = AT1_U16(data_len);
    ring->port_num = AT1_U16(channel);
    ring->aid_bitmap = 0;
    ring->double_mode = AT1_BOOL(double_mode);
    ring->aid_bitmap = AT1_U16(aid_mask | (1u << my_aid));
    member_count = MATH_CountPopulation(AT1_U16(aid_mask | (1u << my_aid)));
    ring->port = AT1_U16(member_count);
    ring->data_set_length = AT1_U16(data_len * member_count);
    if (ring->data_set_length > 508) {
        ring->aid_bitmap = 0;
        return WM_ERRCODE_INVALID_PARAM;
    }
    ring->data_set_length += 4;
    ring->state = 1;
    if (!my_aid) {
        u32 active_mask = peers | 1;
        init_j = 0;
        do {
            ring->slots[init_j][0] = AT1_U16(ring->aid_bitmap & active_mask);
            init_j++;
        } while (init_j < 4);
        AT1_WM_SET_PORT_CB_PTR(channel, WMi_DataSharingParentCb, ring);
        slot_buf = AT1_U8_PTR(ring);
        for (slot_i = 0; slot_i < (ring->double_mode != 1 ? 1 : 2); slot_i++) {
            ring->write_idx = AT1_U16((ring->write_idx + 1) & WM_DS_RING_MASK);
            err = WMi_SetMPDataToPortEx(AT1_FN_PTR(WMi_DataSharingPortCallback), ring, slot_buf,
                                        ring->data_set_length, AT1_U16(ring->aid_bitmap & peers),
                                        ring->port_num, 1);
            if (err == WM_ERRCODE_SEND_QUEUE_FULL) {
                ring->seq_nums[slot_i] = 65535;
                ring->send_idx = AT1_U16((ring->send_idx + 1) & WM_DS_RING_MASK);
            } else if (err != WM_ERRCODE_SUCCESS && err != WM_ERRCODE_OPERATING) {
                ring->state = WM_DS_STATE_ERROR;
                return 1;
            }
            slot_buf += 512;
        }
    } else {
        ring->send_idx = 3;
        AT1_WM_SET_PORT_CB_PTR(channel, WMi_DataSharingChildCb, ring);
    }
    return WM_ERRCODE_SUCCESS;
}
