// FUN_020ba648 - readable. matched: src/arm9/FUN_020ba648.c
/* Deleting destructor for an async file task: abort, close file, unlink, and free memory. */
#include <psz_engine_v4.h>

AsyncTaskNode *AsyncFileTask_Delete(AsyncTaskNode *task)
{
    task->vtbl = ENG4_VTBL_PTR(g_AsyncTaskVtbl);
    AsyncFileTask_Abort(task);
    if (task->state != ASYNC_TASK_STATE_CLOSED)
        FS_CloseFile(&task->file);
    TaskNode_Dtor(task);
    HeapSys_FreeSmall(task);
    return task;
}
