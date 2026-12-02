// FUN_020b9ebc - readable. matched: src/arm9/FUN_020b9ebc.c
/* Traverse a task node's children, processing pending deletions, detaches, and recursive ticks. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void TaskTree_UpdateChildren(TaskNodeCpp *root)
{
    TaskNodeCpp *cursor = root->first_child;

    while (root->first_child && cursor) {
        TaskNodeCpp *child = cursor;
        u32 child_flags;

        cursor = child->next;
        child_flags = child->flags;
        if (ENG5_IS_BIT_SET(child_flags, TASK_FLAG_ANY_PENDING)) {
            if (ENG5_IS_BIT_SET(child_flags, TASK_FLAG_DELETE)) {
                child->flags &= ~TASK_FLAG_DELETE;
                child_flags = child->flags;
                if (!ENG5_IS_BIT_SET(child_flags, TASK_FLAG_DESTROYED)) {
                    if (child)
                        child->DestroySelf();
                    continue;
                }
            }
            if (ENG5_IS_BIT_SET(child_flags, TASK_FLAG_DETACH)) {
                TaskNode_DetachChildren(child);
                child->OnTick();
                child->flags &= ~TASK_FLAG_DETACH;
            }
        } else {
            child->OnTick();
            if (!ENG5_IS_BIT_SET(child->flags, TASK_FLAG_SKIP_CHILDREN))
                TaskTree_UpdateChildren(child);
        }
    }
}

#ifdef __cplusplus
}
#endif
