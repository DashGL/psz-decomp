// FUN_020ba028 - readable. matched: src/arm9/FUN_020ba028.c
/* Return 1 if the async task record ID matches target_id, else 0. */
#include <psz_engine.h>

s32 AsyncTask_MatchesId(AsyncTaskRecord *task, u32 target_id)
{
    if (task->task_id == target_id)
        return 1;
    return 0;
}
