// FUN_020ba000 - readable. matched: src/arm9/FUN_020ba000.c
/* Return 1 if every node in the async task linked list has its active flag clear, else 0. */
#include <psz_engine.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 AsyncTaskList_IsAllIdle(AsyncTaskNodeCpp *node)
{
    while (node) {
        s32 is_active = ENGINE_FLAG_BIT(node->flags & ASYNC_TASK_FLAG_ACTIVE);

        if (is_active)
            return 0;
        node = node->next;
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
