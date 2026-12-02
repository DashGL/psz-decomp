// FUN_020ba620 - readable. matched: src/arm9/FUN_020ba620.c
/* Destroy an async file task in place by aborting, closing its file if open, and unlinking. */
#include <psz_engine_v4.h>

AsyncTaskNode *AsyncFileTask_Dtor(AsyncTaskNode *task)
{
    task->vtbl = ENG4_VTBL_PTR(g_AsyncTaskVtbl);
    AsyncFileTask_Abort(task);
    if (task->state != ASYNC_TASK_STATE_CLOSED)
        FS_CloseFile(&task->file);
    TaskNode_Dtor(task);
    return task;
}
