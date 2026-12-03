// FUN_020d3cc8 - readable. matched: src/arm9/FUN_020d3cc8.c
/* Insert an out-of-order reliable GT2 message into the incoming queue and transmit NACKs for any detected sequence gap. */
#include "psz_arm9_final_d.h"

int FdGt2_InsertIncomingMessage(FdGt2Conn *conn, int msg_type, int seq_num, void *payload, int len, int *dropped_out)
{
    int count = FdGs_DArrayLength(conn->in_queue);
    int idx;
    FdGt2QueueEntry entry;

    for (idx = 0; idx < count; idx++) {
        FdGt2QueueEntry *cur = FdGs_DArrayNth(conn->in_queue, idx);
        if (cur->seq == seq_num) {
            *dropped_out = 0;
            return 1;
        }
        if (FdGt2_SeqDiff(cur->seq, seq_num) > 0)
            break;
    }
    if (FdGt2_RingBufFreeSpace(&conn->in_buf) < len) {
        *dropped_out = 1;
        return 1;
    }
    entry.buf_offset = conn->in_buf.len;
    entry.len = len;
    entry.msg_type = msg_type;
    entry.seq = FD_AS_U16(seq_num);
    FdGs_DArrayInsertSorted(conn->in_queue, &entry, FD_FN_PTR(FdGt2_CompareQueueEntry));
    if (count + 1 != FdGs_DArrayLength(conn->in_queue)) {
        *dropped_out = 1;
        return 1;
    }
    FdGt2_RingBufWrite(&conn->in_buf, payload, len);
    if (count == 0) {
        if (!FdGt2_SendNackRange(conn, conn->expected_in_seq, FD_AS_U16(seq_num - 1)))
            return 0;
    } else {
        FdGt2QueueEntry *last = FdGs_DArrayNth(conn->in_queue, count);
        if (last->seq == seq_num) {
            FdGt2QueueEntry *prev = FdGs_DArrayNth(conn->in_queue, count - 1);
            if (FD_AS_U16(FdGt2_SeqDiff(seq_num, prev->seq)) > 1) {
                if (!FdGt2_SendNackRange(conn, FD_AS_U16(prev->seq + 1), FD_AS_U16(seq_num - 1)))
                    return 0;
            }
        }
    }
    *dropped_out = 0;
    return 1;
}
