// FUN_020ba494 - readable. matched: src/arm9/FUN_020ba494.c
/* Cancel every pending async file task owned by target and flush the manager task list. */
#include <psz_engine_v4.h>

void AsyncFileMgr_CancelByTarget(void *target)
{
    if (target) {
        AsyncTaskNode *mgr = g_AsyncFileMgr;

        if (mgr) {
            AsyncTaskNode *cur = mgr->child_head;

            while (cur) {
                if (cur->target_owner == target)
                    AsyncFileTask_MarkCancel(cur);
                cur = cur->next;
            }
            mgr = g_AsyncFileMgr;
            if (mgr)
                TaskNode_FlushDeleted(mgr);
        }
    }
}
