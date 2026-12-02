// FUN_020ba518 - readable. matched: src/arm9/FUN_020ba518.c
/* Construct a direct async file read task, assign a unique request ID, and copy its FSFile. */
#include <psz_engine_v4.h>

AsyncTaskNode *AsyncFileTask_CtorDirect(
    AsyncTaskNode *task, const FSFileCopyLayout *src_file,
    void *dst_buf, u32 read_size, void *callback, void *owner_target, void *parent)
{
    TaskNode_Ctor(task, parent);
    task->vtbl = ENG4_VTBL_PTR(g_AsyncTaskVtblSym);
    task->state = ASYNC_TASK_STATE_PENDING;
    task->dst_buf = dst_buf;
    task->read_size = read_size;
    task->callback = callback;
    task->target_owner = owner_target;
    task->staging_buf = 0;
    task->buf_capacity = 0;
    task->extra_param = 0;
    task->request_id = 0;
    task->request_id = ++g_AsyncNextRequestId;
    FSFile_CopyDescriptor(ENG4_TO_PTR(&task->file), src_file);
    return task;
}
