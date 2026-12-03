// FUN_020c48e8 - readable. matched: src/arm9/FUN_020c48e8.c
/* Encrypt a save slot payload into an aligned buffer, lock backup memory, and launch an async card write. */
#include "psz_game_v10.h"

int SaveTask_StartAsyncWrite(G10SaveTask *task, int slot, int src_buf, int *status_out)
{
    int card_addr;
    int card_len;

    if (!G10_SaveCanStart(task))
        return 0;
    card_addr = 0;
    card_len = 0;
    if (!G10_SavePrepareSlot(task, slot, &card_addr, &card_len)) {
        void (*fail_cb)(int) = task->on_read_fail;
        if (fail_cb)
            fail_cb(0);
        return 0;
    }
    if (!G10_SaveValidateSlot(task, slot))
        return 0;
    task->write_buf = src_buf;
    G10_SaveReleaseBuffers(task);
    task->read_len = card_len;
    task->read_buf = G10_AS_INT(G10_AllocAlignedHeap(task->read_len, G10_SAVE_BUF_ALIGN));
    G10_SaveCryptBuffer(task, src_buf, task->read_buf, task->read_len);
    src_buf = task->read_buf;
    G10_CardLockBackup(G10_AS_U16(task->lock_id));
    if (G10_SELECT_BOOL(G10_AS_U8(G10_CardHasEraseWrite()) == 1) == 1)
        G10_CardStartAsyncOp(src_buf, card_addr, card_len, G10_SaveAsyncDoneCb, slot, 1, 8, 10, 2);
    else
        G10_CardStartAsyncOp(src_buf, card_addr, card_len, G10_SaveAsyncDoneCb, slot, 1, 7, 10, 2);
    task->op_mode = G10_SAVE_MODE_READ_OR_WRITE;
    task->active_slot = slot;
    task->result_out_ptr = status_out;
    if (status_out)
        *status_out = G10_SAVE_STATUS_BUSY;
    task->last_result = G10_SAVE_STATUS_BUSY;
    return 1;
}
