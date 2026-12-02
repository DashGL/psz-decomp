// FUN_020ba26c - readable. matched: src/arm9/FUN_020ba26c.c
/* Return the active task node at slot 7 if present and its virtual state equals 1. */
#include <psz_engine_ext.h>

#ifdef __cplusplus
extern "C" {
#endif

AsyncTaskNodeVtblCpp *AsyncTaskMgr_GetActiveTask(AsyncTaskNodeVtblCpp **mgr_slots)
{
    AsyncTaskNodeVtblCpp *task = mgr_slots[7];

    if (task) {
        if (task->GetState() == ASYNC_TASK_STATE_ACTIVE)
            return task;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
