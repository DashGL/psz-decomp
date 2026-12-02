// FUN_020ba748 - readable. matched: src/arm9/FUN_020ba748.c
/* Close an async file task if pending or reading, transition to closed, and set abort flag. */
#include <psz_engine_v4.h>

void AsyncFileTask_Abort(AsyncTaskNode *task)
{
    if (task->state <= ASYNC_TASK_STATE_READING) {
        FS_CloseFile(&task->file);
        task->state = ASYNC_TASK_STATE_CLOSED;
    }
    task->flags |= ASYNC_TASK_FLAG_ABORTED;
}
