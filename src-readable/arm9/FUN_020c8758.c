// FUN_020c8758 - readable. matched: src/arm9/FUN_020c8758.c
/* Unregister a named task handler from GameSpy Core by its 16-byte task name tag. */
#include "psz_upper_v7.h"

s32 GsCore_UnregisterTask(char *task_name)
{
    GsCoreTaskEntry lookup_task;
    s32 task_idx;
    GsCoreState *core = GsCore_GetContext();
    if (!core->initialized)
        return GS_CORE_ERR_NOT_INIT;
    if (!task_name || !task_name[0])
        return GS_CORE_ERR_BAD_PARAM;
    UPPER7_COPY_B16(&lookup_task.task_name, task_name);
    if ((task_idx = GsArray_Search(core->task_array, &lookup_task, UPPER7_FN_TO_VOIDPTR(GsCore_CompareTaskName), 0, 0)) != -1)
        GsArray_FreeAndDeleteAt(core->task_array, task_idx);
    return GS_CORE_ERR_OK;
}
