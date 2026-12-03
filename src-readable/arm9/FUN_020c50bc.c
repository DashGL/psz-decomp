// FUN_020c50bc - readable. matched: src/arm9/FUN_020c50bc.c
/* Advance an async card-copy task: start card write, wait for completion, and invoke callback. */
#include "psz_upper_v7.h"

#ifdef __cplusplus
extern "C" {
#endif

void CardCopyTask_Step(UpperCardCopyTask *task)
{
    switch (task->state) {
    case 0:
        if (CardTask_CanStart(task)) {
            if (CardTask_StartAsyncOp(task->slot_index, task->payload_buf, &task->result_code)) {
                task->state = 1;
                return;
            }
            if (task->done_cb) {
                task->state = 2;
                task->on_finish();
                task->result_code = CardSave_GetLastError();
                task->done_cb(task->result_code);
                return;
            }
        }
        break;
    case 1:
        if (task->result_code != UPPER_CARD_TASK_BUSY) {
            task->state = 2;
            task->on_finish();
            if (task->done_cb)
                task->done_cb(task->result_code);
            if (task->commit_flag && task->result_code == 0)
                CardSave_NotifyCommitted();
        }
        break;
    case 2:
        break;
    }
}

#ifdef __cplusplus
}
#endif
