// FUN_02060b94 - readable. matched: src/arm9/FUN_02060b94.c
/* Round-robin select a ready multiboot file with waiting children and send its entry header over MP. */
#include "psz_arm_tail_v1.h"

int MBi_CommParentSendKick(void)
{
    u8 pkt_req[6];
    u8 file_waiters[16];
    int selected_file = -1;
    u16 target_bitmap = 0;
    u16 aid;
    u8 *work_raw;

    AT1_MI_CpuFill8(file_waiters, 0, sizeof(file_waiters));
    work_raw = g_MbParentWorkRaw;
    for (aid = 1; aid <= MB_MAX_CHILD_AID; aid++) {
        if (AT1_MB_RAW_CHILD_STATE(work_raw, aid) == MB_CHILD_STATE_REQ_ENTRY) {
            s8 file_id = AT1_MB_RAW_CHILD_FILE(work_raw, aid);
            file_waiters[file_id]++;
        }
    }
    {
        u8 scan_idx = g_MbSendFileCursor;
        u8 step;
        for (step = 0; step < 16; step++) {
            scan_idx = AT1_U8((scan_idx + 1) % 16);
            if (AT1_MB_RAW_FILE_ACTIVE(work_raw, scan_idx) && file_waiters[scan_idx]) {
                selected_file = AT1_S8(scan_idx);
                break;
            }
        }
    }
    if (selected_file == -1)
        return MB_COMM_NO_TARGET;
    g_MbSendFileCursor = AT1_U8(selected_file);
    for (aid = 1; aid <= MB_MAX_CHILD_AID; aid++)
        if (AT1_MB_RAW_CHILD_STATE(work_raw, aid) == MB_CHILD_STATE_REQ_ENTRY &&
            AT1_MB_RAW_CHILD_FILE(work_raw, aid) == selected_file)
            target_bitmap = AT1_U16(target_bitmap | (1 << aid));
    pkt_req[0] = MB_ENTRY_HEADER_TYPE;
    *AT1_U16_PTR(pkt_req + 2) = AT1_U16(selected_file);
    {
        void *payload_dst = MBi_BuildSendPacketHeader(pkt_req, work_raw);
        if (payload_dst)
            AT1_MI_CpuCopy8(AT1_MB_RAW_FILE_DESC(g_MbParentWorkRaw, selected_file), payload_dst, MB_ENTRY_PAYLOAD_SIZE);
    }
    return MBi_SendParentMpData(MB_COMM_SEND_ENTRY_SIZE, target_bitmap, AT1_U32(g_MbParentWorkRaw));
}
