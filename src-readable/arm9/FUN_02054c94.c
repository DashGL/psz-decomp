// FUN_02054c94 - readable. matched: src/arm9/FUN_02054c94.c
/* Advance Wireless Manager data-sharing ring buffers for parent and child stations. */
#include "psz_arm9_final_b.h"

int WM_StepDataSharing(FbWmDataSharingInfo *ring, const void *send_buf, void *recv_buf)
{
    u32 my_aid, peer_mask, slot;
    int err_code, got_packet, has_local, status;
    u8 *entry;

    status = FbWm_CheckState(2, 9, 10);
    if (status)
        return status;
    if (!ring)
        return 6;
    if (!send_buf)
        return 6;
    if (!recv_buf)
        return 6;

    my_aid = FbWm_GetAid();
    if (!my_aid)
        peer_mask = FbWm_GetConnectedBitmap();
    if (ring->state == 5)
        return 1;
    if (ring->state != 1 && ring->state != 4)
        return 3;

    status = 5;
    if (!my_aid) {
        got_packet = 0;
        has_local = 0;
        if (ring->state == 4) {
            ring->state = 1;
            slot = (ring->write_index + 3) & 3;
            err_code = FbWm_SetMPDataToPort(FbWm_OnDsSendDone, ring, ring->ds[slot], ring->data_set_length, FB_U16(ring->aid_bitmap & peer_mask), ring->port, 1);
            if (err_code == 7) {
                ring->seq_num[slot] = 65535;
                ring->send_index = FB_U16((ring->send_index + 1) & 3);
            } else if (err_code && err_code != 2) {
                ring->state = 5;
                return 1;
            }
        }
        if (ring->read_index != ring->send_index) {
            FB_U16_AT(ring->ds[ring->read_index], 0) |= 1;
            FbMi_CpuCopy16(ring->ds[ring->read_index], recv_buf, 512);
            got_packet = 1;
            status = 0;
            ring->current_seq_num = ring->seq_num[ring->read_index];
            ring->read_index = FB_U16((ring->read_index + 1) & 3);
            if (!ring->double_mode && peer_mask && FB_U16_AT(ring->ds[ring->write_index], 0) == 1)
                has_local = 1;
            else
                has_local = 0;
        }
        FbWm_DsUpdateRecv(ring, 0);
        if (got_packet) {
            FbWm_DsStoreSend(ring, 0, send_buf);
            if (!ring->double_mode)
                FbWm_DsUpdateRecv(ring, has_local);
        }
    } else {
        got_packet = 0;
        if (ring->state == 4) {
            ring->state = 1;
            got_packet = 1;
        } else if (ring->read_index != ring->write_index) {
            u16 *hdr = FB_U16_PTR(ring->ds[ring->read_index]);

            if (!(*hdr & 1))
                *hdr |= 1;
            else {
                FbMi_CpuCopy16(ring->ds[ring->read_index], recv_buf, 512);
                got_packet = 1;
                status = 0;
                ring->current_seq_num = ring->seq_num[ring->read_index];
                ring->read_index = FB_U16((ring->read_index + 1) & 3);
            }
        }
        if (got_packet) {
            entry = ring->ds[ring->send_index];
            FbMi_CpuCopy16(send_buf, entry + 32, ring->data_length);
            err_code = FbWm_SetMPDataToPort(FbWm_OnDsSendDone, ring, entry + 32, ring->data_length, ring->aid_bitmap, ring->port, 1);
            ring->send_index = FB_U16((ring->send_index + 1) & 3);
            if (err_code != 2 && err_code) {
                ring->state = 5;
                status = 1;
            }
        }
    }
    return status;
}
