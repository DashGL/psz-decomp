// FUN_020c7eb0 - readable. matched: src/arm9/FUN_020c7eb0.c
/* Notify the GameSpy Core shutdown callback and every registered task's shutdown hook. */
#include "psz_upper_v2.h"

void GsCore_NotifyShutdown(void *unused_obj)
{
    s32 task_idx;
    GsCoreState *core;
    s32 task_count;
    void (*notify_fn)(s32, void *);
    core = GsCore_GetContext();
    notify_fn = core->shutdown_notify;
    if (notify_fn)
        notify_fn(GS_CORE_SHUTDOWN_CODE, core->callback_param);
    task_count = GsArray_GetLength(core->task_array);
    for (task_idx = 0; task_idx < task_count; task_idx++) {
        GsCoreTaskEntry *task = GsArray_Nth(core->task_array, task_idx);
        notify_fn = task->shutdown_notify;
        if (notify_fn)
            notify_fn(GS_CORE_SHUTDOWN_CODE, task->notify_param);
    }
}
