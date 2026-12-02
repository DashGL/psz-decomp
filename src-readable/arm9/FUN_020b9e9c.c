// FUN_020b9e9c - readable. matched: src/arm9/FUN_020b9e9c.c
/* Destroy every task currently linked at the head of list_owner via its virtual destructor. */
#include <psz_engine_v2.h>

void TaskList_DestroyAll(TaskListOwner *list_owner)
{
    TaskLinkNode *cur_node;

    while ((cur_node = list_owner->head)) {
        TaskObj *task_obj = cur_node->task;
        if (task_obj)
            task_obj->vtbl->destroy(task_obj);
    }
}
