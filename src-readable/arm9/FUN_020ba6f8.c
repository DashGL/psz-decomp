// FUN_020ba6f8 - readable. matched: src/arm9/FUN_020ba6f8.c
/* Start the NitroSDK asynchronous read for a pending task into its staging or target buffer. */
#include <psz_engine_v4.h>

void AsyncFileTask_BeginRead(AsyncTaskNode *task)
{
    s32 read_ok;

    if (task->state == ASYNC_TASK_STATE_PENDING) {
        if (task->staging_buf)
            read_ok = FS_ReadFileAsync(&task->file, task->staging_buf, task->read_size);
        else
            read_ok = FS_ReadFileAsync(&task->file, task->dst_buf, task->read_size);
        if (read_ok > 0)
            task->state = ASYNC_TASK_STATE_READING;
        else
            task->state = ASYNC_TASK_STATE_ERROR;
    }
}
