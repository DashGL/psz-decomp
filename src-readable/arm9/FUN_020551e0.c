// FUN_020551e0 - readable. matched: src/arm9/FUN_020551e0.c
/* Child-side WM data-sharing port callback: copy incoming dataset payload into the write ring slot. */
#include "psz_arm_tail_v1.h"

void WMi_DataSharingChildCb(At1WmPortRecvMsg *msg)
{
    u8 *ds_raw = msg->ds_info_raw;

    if (!ds_raw)
        return;
    if (!msg->err_code) {
        u16 state_code = msg->state;
        switch (state_code) {
        case WM_STATECODE_PORT_RECV: {
            u32 recv_len;
            int aid_mask;
            u16 *recv_words = msg->data;
            recv_len = msg->length;
            aid_mask = *recv_words;
            {
                int my_aid = AT1_WM_GET_AID_ARG(state_code);
                if (recv_len != AT1_U16_AT(ds_raw, 0x814))
                    if (recv_len > 0x200)
                        recv_len = 0x200;
                if (recv_len < 4)
                    return;
                if (aid_mask & (1 << my_aid)) {
                    AT1_WM_CALL_MI_COPY16(recv_words, AT1_WM_DS_RING_SLOT(ds_raw, AT1_U16_AT(ds_raw, 0x808)), recv_len);
                    AT1_WM_DS_SEQ_SLOT(ds_raw, AT1_U16_AT(ds_raw, 0x808)) = AT1_INT(msg->aid) >> 1;
                    AT1_U16_AT(ds_raw, 0x808) = (AT1_U16_AT(ds_raw, 0x808) + 1) & WM_DS_RING_MASK;
                }
            }
            break;
        }
        case 7:
        case 9:
        case 0x19:
        case 0x1a:
            break;
        default:
            return;
        }
    } else
        AT1_U16_AT(ds_raw, 0x81c) = WM_DS_STATE_ERROR;
}
