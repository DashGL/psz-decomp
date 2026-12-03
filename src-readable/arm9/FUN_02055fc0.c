// FUN_02055fc0 - readable. matched: src/arm9/FUN_02055fc0.c
/* Execute a chunked CARD save-backup PXI operation (read/write/verify/erase), then release lock and invoke callback. */
#include "psz_arm_tail_v1.h"

void CARDi_BackupTaskProc(void *work_raw)
{
    At1CardCommonWork *work = AT1_CARD_WORK(work_raw);
    u32 mode, chunk_limit;
    void *scratch_buf;
    u32 command, retries, chunk_len, irq_state;
    void *cb_arg;
    At1CardDoneCbPtr done_cb;

    command = work->req_type;
    mode = work->req_mode;
    retries = work->retry_count;
    chunk_limit = 256;
    AT1_CardNotifyInit(g_CardInitToken);
    if (command == 11)
        chunk_limit = CARDi_GetBackupPageSize();
    else if (command == 15)
        chunk_limit = g_CardResultBufWordsPtr[8];
    scratch_buf = AT1_CARD_SCRATCH_BYTE(work);
    do {
        chunk_len = work->length;
        if (chunk_limit < chunk_len)
            chunk_len = chunk_limit;
        work->result_buf->byte_len = chunk_len;
        if (AT1_VOL_U32(work->flags) & CARD_BACKUP_CANCEL_BIT) {
            AT1_VOL_U32(work->flags) &= ~CARD_BACKUP_CANCEL_BIT;
            work->result_buf->result = CARD_BACKUP_RESULT_CANCELED;
            break;
        }
        switch (mode) {
        case 0:
            DC_InvalidateRange(scratch_buf, chunk_len);
            work->result_buf->src_offset = work->src_addr;
            work->result_buf->dst_ptr = scratch_buf;
            break;
        case 1:
        case 2:
            AT1_MI_CpuCopy8(AT1_PTR(work->src_addr), scratch_buf, chunk_len);
            AT1_DC_FlushRange(scratch_buf, chunk_len);
            DC_WaitWriteBufferEmpty();
            work->result_buf->src_offset = AT1_INT(scratch_buf);
            work->result_buf->dst_ptr = AT1_PTR(work->dst_addr);
            break;
        case 3:
            work->result_buf->src_offset = work->src_addr;
            work->result_buf->dst_ptr = AT1_PTR(work->dst_addr);
            break;
        }
        if (!CARDi_RequestPxi(work, command, retries))
            break;
        if (mode == 2) {
            if (!CARDi_RequestPxi(work, 9, 1))
                break;
        } else if (!mode)
            AT1_MI_CpuCopy8(scratch_buf, AT1_PTR(work->dst_addr), chunk_len);
        work->src_addr += chunk_len;
        work->dst_addr += chunk_len;
        work->length -= chunk_len;
    } while (work->length);
    done_cb = AT1_CARD_CALL_DONE_PTR(work);
    cb_arg = AT1_PTR(work->callback_arg);
    irq_state = AT1_OS_DisableInterrupts();
    work->flags &= ~CARD_STAT_CLEAR_MASK;
    OS_WakeupThreadDirect(&work->busy_queue);
    if (work->flags & CARD_STAT_TASK_WAKEUP)
        OS_WakeupThreadDirectSingle(AT1_CARD_LOCK_THREAD_ADDR(work));
    AT1_OS_RestoreInterrupts(irq_state);
    if (done_cb)
        done_cb(cb_arg);
}
