// FUN_020ba4d8 - readable. matched: src/arm9/FUN_020ba4d8.c
/* Find an async file task by sequential request ID, cancel it, and return 1 if found. */
#include <psz_engine_v4.h>

s32 AsyncFileMgr_CancelByRequestId(u32 request_id)
{
    AsyncTaskNode *mgr = g_AsyncFileMgr;
    s32 matched = 0;

    if (mgr) {
        AsyncTaskNode *cur = mgr->child_head;

        while (cur) {
            if (request_id == cur->request_id) {
                AsyncFileTask_MarkCancel(cur);
                matched = 1;
                break;
            }
            cur = cur->next;
        }
    }
    return matched;
}
