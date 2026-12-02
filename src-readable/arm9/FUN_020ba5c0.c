// FUN_020ba5c0 - readable. matched: src/arm9/FUN_020ba5c0.c
/* Construct a buffered async file read task with tail-aligned staging buffer calculation. */
#include <psz_engine_v4.h>

AsyncTaskNode *AsyncFileTask_CtorBuffered(
    AsyncTaskNode *task, const FSFileCopyLayout *src_file,
    u8 *dst_buf, u32 read_size, s32 buf_capacity, s32 extra_param,
    void *callback, void *owner_target, void *parent)
{
    TaskNode_Ctor(task, parent);
    task->vtbl = ENG4_VTBL_PTR(g_AsyncTaskVtblSym);
    task->state = ASYNC_TASK_STATE_PENDING;
    task->dst_buf = dst_buf;
    task->read_size = read_size;
    task->callback = callback;
    task->target_owner = owner_target;
    task->buf_capacity = buf_capacity;
    task->extra_param = extra_param;
    task->request_id = ++g_AsyncNextRequestId;
    FSFile_CopyDescriptor(ENG4_TO_PTR(&task->file), src_file);
    task->staging_buf = dst_buf + buf_capacity - read_size;
    return task;
}
