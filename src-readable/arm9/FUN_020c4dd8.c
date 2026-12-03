// FUN_020c4dd8 - readable. matched: src/arm9/FUN_020c4dd8.c
/* Complete an async backup card transfer, verify write CRC or validate read data, unlock card, and store result. */
#include "psz_game_v10.h"

void SaveTask_FinishCallback(G10SaveTask *task)
{
    task->last_result = G10_CardGetResultCode();
    G10_CardUnlockBackup(G10_AS_U16(task->lock_id));
    if (task->op_mode == G10_SAVE_MODE_WRITE) {
        G10_SaveCryptBuffer(task, task->write_buf, task->write_buf, task->write_len);
        if (task->expected_crc != G10_SaveComputeCrc(task, task->write_buf, task->write_len))
            task->last_result = G10_SAVE_ERR_VERIFY_MISMATCH;
        task->write_buf = 0;
        task->write_len = 0;
    } else {
        int computed_crc;
        G10_SaveCryptBuffer(task, task->read_buf, task->read_buf, task->read_len);
        computed_crc = G10_SaveComputeCrc(task, task->read_buf, task->read_len);
        if (!G10_SaveValidateRead(task, task->active_slot, computed_crc) && task->on_read_fail) {
            G10_SaveReleaseBuffers(task);
            task->on_read_fail(0);
        }
    }
    G10_SaveReleaseBuffers(task);
    task->op_mode = 0;
    if (task->result_out_ptr) {
        *task->result_out_ptr = task->last_result;
        task->result_out_ptr = 0;
    }
    task->active_slot = -1;
}
