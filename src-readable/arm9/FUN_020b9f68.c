// FUN_020b9f68 - readable. matched: src/arm9/FUN_020b9f68.c
/* Traverse a task node's children to prune deleted and detached subtrees without ticking. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void TaskTree_PruneChildren(TaskNodePruneCpp *root)
{
    TaskNodePruneCpp *cursor = root->first_child;

    while (root->first_child && cursor) {
        TaskNodePruneCpp *child = cursor;

        cursor = child->next;
        if (child->HasFlag(TASK_FLAG_ANY_PENDING)) {
            if (child->HasFlag(TASK_FLAG_DELETE)) {
                child->flags &= ~TASK_FLAG_DELETE;
                if (!child->HasFlag(TASK_FLAG_DESTROYED)) {
                    delete child;
                    continue;
                }
            }
            if (child->HasFlag(TASK_FLAG_DETACH)) {
                TaskNode_DetachChildren(child);
                child->flags &= ~TASK_FLAG_DETACH;
            }
        } else if (!child->HasFlag(TASK_FLAG_SKIP_CHILDREN))
            TaskTree_PruneChildren(child);
    }
}

#ifdef __cplusplus
}
#endif
